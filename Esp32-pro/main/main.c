/*
 * main.c — Pro Controller ESP32
 *
 * Initialise le hardware, enregistre les callbacks, démarre le BT.
 * GPIO 16 actif au démarrage → mode configuration web (sans Bluetooth).
 *
 * Cible ESP-IDF 6 (ADC oneshot et bus I2C maître)
 */
#include "bt_types.h"
#include "btn_mapping.h"
#include "web_config.h"
#include "driver/i2c_master.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"
#include "esp_timer.h"

static const char* TAG = "main";

// ── Niveau batterie courant (lu toutes les 30s) ───────────────
uint8_t g_battery_level = 6;

// ── Callbacks (pointeurs définis dans bt_types.h) ─────────────
void (*g_btn_cb)(void)   = NULL;
void (*g_stick_cb)(void) = NULL;

// ── MCP23017 ──────────────────────────────────────────────────
#define MCP_IODIRA  0x00
#define MCP_IODIRB  0x01
#define MCP_GPPUA   0x0C
#define MCP_GPPUB   0x0D
#define MCP_GPIOA   0x12
#define MCP_GPIOB   0x13
#define MCP_I2C_TIMEOUT_MS 10

static i2c_master_dev_handle_t mcp_device;
#ifdef CONFIG_PROCON_BOARD_RJ45
static i2c_master_dev_handle_t mcp_extension;
static i2c_master_dev_handle_t battery_gauge;
static int battery_percent = -1;
#endif

static esp_err_t mcp_write(i2c_master_dev_handle_t device, uint8_t reg, uint8_t val) {
    uint8_t buf[2] = {reg, val};
    return i2c_master_transmit(device, buf, sizeof(buf), MCP_I2C_TIMEOUT_MS);
}

static esp_err_t read_i2c_register(i2c_master_dev_handle_t device, uint8_t reg,
                                  uint8_t *data, size_t length) {
    return i2c_master_transmit_receive(device, &reg, 1, data, length, MCP_I2C_TIMEOUT_MS);
}

static void mcp_init_inputs(i2c_master_dev_handle_t device) {
    ESP_ERROR_CHECK(mcp_write(device, MCP_IODIRA, 0xFF));
    ESP_ERROR_CHECK(mcp_write(device, MCP_IODIRB, 0xFF));
    ESP_ERROR_CHECK(mcp_write(device, MCP_GPPUA, 0xFF));
    ESP_ERROR_CHECK(mcp_write(device, MCP_GPPUB, 0xFF));
}

// Retourne les 16 bits du MCP, 1 = bouton enfoncé (inversé car actif bas)
static uint16_t mcp_read_buttons(void) {
    uint8_t a, b;
    if (read_i2c_register(mcp_device, MCP_GPIOA, &a, 1) != ESP_OK ||
        read_i2c_register(mcp_device, MCP_GPIOB, &b, 1) != ESP_OK)
        return 0;
    uint16_t pressed = ~((uint16_t)(b << 8) | a);
#ifdef CONFIG_PROCON_BOARD_RJ45
    // Garder les indices logiques utilisés par les profils existants.
    pressed &= ~((1u << BTN_ZR) | (1u << BTN_DPAD_DOWN));
    uint8_t extension;
    if (read_i2c_register(mcp_extension, MCP_GPIOA, &extension, 1) == ESP_OK) {
        if (!(extension & 1u)) pressed |= 1u << BTN_ZR;
        if (!(extension & 2u)) pressed |= 1u << BTN_DPAD_DOWN;
    }
#endif
    return pressed;
}

static void read_phys_inputs(uint16_t *mcp, bool *l3, bool *r3) {
    *mcp = mcp_read_buttons();
    *l3  = !gpio_get_level(PIN_LSTICK_BTN);
    *r3  = !gpio_get_level(PIN_RSTICK_BTN);
}

// ── GPIO 16 — détection mode config au boot ──────────────────
static bool config_mode_at_boot(void) {
    gpio_config_t cfg = {
        .pin_bit_mask = 1ULL << PIN_CONFIG_MODE,
        .mode         = GPIO_MODE_INPUT,
        .pull_up_en   = GPIO_PULLUP_ENABLE,
    };
    gpio_config(&cfg);
    vTaskDelay(pdMS_TO_TICKS(50));
    return !gpio_get_level(PIN_CONFIG_MODE);
}

// ── LEDs ──────────────────────────────────────────────────────
static const int LED_PINS[4] = {PIN_LED_1, PIN_LED_2, PIN_LED_3, PIN_LED_4};

void leds_set_player(uint8_t mask) {
    for (int i = 0; i < 4; i++)
        gpio_set_level(LED_PINS[i], (mask >> i) & 1);
}

static void led_home(bool on) {
    gpio_set_level(PIN_LED_HOME, on ? 1 : 0);
}

static void leds_flash(int n, int ms) {
    for (int i = 0; i < n; i++) {
        leds_set_player(0x0F); vTaskDelay(pdMS_TO_TICKS(ms));
        leds_set_player(0x00); vTaskDelay(pdMS_TO_TICKS(ms));
    }
}

static void leds_config_mode_blink(void *arg) {
    (void)arg;
    while (1) {
        leds_set_player(0x0A);
        vTaskDelay(pdMS_TO_TICKS(300));
        leds_set_player(0x00);
        vTaskDelay(pdMS_TO_TICKS(300));
    }
}

// ── Vibration ────────────────────────────────────────────────
static esp_timer_handle_t vibration_timer;
static portMUX_TYPE vibration_lock = portMUX_INITIALIZER_UNLOCKED;
static int64_t vibration_deadline_us;
static int64_t vibration_limit_us;
static int64_t vibration_request_end_us;

// ── ADC oneshot (ESP-IDF 5.x) ───────────────────────────────
// Une seule unité ADC1 est partagée par les quatre axes et la batterie.
static adc_oneshot_unit_handle_t s_adc_handle;
#ifndef CONFIG_PROCON_BOARD_RJ45
static adc_cali_handle_t s_adc_cali_handle;
static bool s_adc_cali_enabled;
#endif

static void adc_init(void) {
    adc_oneshot_unit_init_cfg_t unit_cfg = {
        .unit_id = ADC_UNIT_1,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&unit_cfg, &s_adc_handle));

    adc_oneshot_chan_cfg_t channel_cfg = {
        .atten = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_12,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(s_adc_handle, ADC_LX, &channel_cfg));
    ESP_ERROR_CHECK(adc_oneshot_config_channel(s_adc_handle, ADC_LY, &channel_cfg));
    ESP_ERROR_CHECK(adc_oneshot_config_channel(s_adc_handle, ADC_RX, &channel_cfg));
    ESP_ERROR_CHECK(adc_oneshot_config_channel(s_adc_handle, ADC_RY, &channel_cfg));
#ifndef CONFIG_PROCON_BOARD_RJ45
    ESP_ERROR_CHECK(adc_oneshot_config_channel(s_adc_handle, ADC_BATTERY, &channel_cfg));

    // Le Vref par défaut est utilisé seulement si l'eFuse de calibration est absent.
    adc_cali_line_fitting_config_t cali_cfg = {
        .unit_id = ADC_UNIT_1,
        .atten = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_12,
        .default_vref = 1100,
    };
    s_adc_cali_enabled =
        adc_cali_create_scheme_line_fitting(&cali_cfg, &s_adc_cali_handle) == ESP_OK;
    if (!s_adc_cali_enabled)
        ESP_LOGW(TAG, "Calibration ADC indisponible, mesure batterie désactivée");
#endif
}

int hardware_adc_read_raw(adc_channel_t channel) {
    int raw;
    ESP_ERROR_CHECK(adc_oneshot_read(s_adc_handle, channel, &raw));
    return raw;
}

static void vibration_timeout(void *arg) {
    // Un ancien rappel peut déjà être en attente pendant un renouvellement.
    portENTER_CRITICAL(&vibration_lock);
    if (esp_timer_get_time() >= vibration_deadline_us) {
        gpio_set_level(PIN_VIBRATION, 0);
    }
    portEXIT_CRITICAL(&vibration_lock);
}

void vibration_start(uint32_t ms) {
    int64_t now = esp_timer_get_time();
    portENTER_CRITICAL(&vibration_lock);
    if (now >= vibration_request_end_us)
        vibration_limit_us = now + VIBRATION_MAX_MS * 1000LL;
    vibration_request_end_us = now + ms * 1000LL;
    vibration_deadline_us = vibration_request_end_us;
    if (vibration_deadline_us > vibration_limit_us)
        vibration_deadline_us = vibration_limit_us;
    int64_t delay_us = vibration_deadline_us - now;
    gpio_set_level(PIN_VIBRATION, delay_us > 0);
    portEXIT_CRITICAL(&vibration_lock);

    esp_timer_stop(vibration_timer);
    if (delay_us > 0 && esp_timer_start_once(vibration_timer, delay_us) != ESP_OK)
        vibration_stop();
}

void vibration_stop(void) {
    esp_timer_stop(vibration_timer);
    portENTER_CRITICAL(&vibration_lock);
    gpio_set_level(PIN_VIBRATION, 0);
    vibration_deadline_us = 0;
    vibration_request_end_us = 0;
    portEXIT_CRITICAL(&vibration_lock);
}

// ── Batterie ─────────────────────────────────────────────────
static void battery_update(void) {
#ifdef CONFIG_PROCON_BOARD_RJ45
    uint8_t soc[2];
    if (read_i2c_register(battery_gauge, 0x04, soc, sizeof(soc)) != ESP_OK) {
        battery_percent = -1;
        return;
    }
    battery_percent = soc[0] > 100 ? 100 : soc[0];
    if (battery_percent <= 15) gpio_set_level(PIN_LED_BATTERY_LOW, 1);
    if (battery_percent >= 18) gpio_set_level(PIN_LED_BATTERY_LOW, 0);
    g_battery_level = battery_percent >= 80 ? 8 : battery_percent >= 50 ? 6 :
                      battery_percent >= 25 ? 4 : battery_percent > 15 ? 2 : 1;
#else
    if (!s_adc_cali_enabled) return;
    int raw;
    int mv;
    if (adc_oneshot_read(s_adc_handle, ADC_BATTERY, &raw) != ESP_OK ||
        adc_cali_raw_to_voltage(s_adc_cali_handle, raw, &mv) != ESP_OK) {
        ESP_LOGW(TAG, "Mesure batterie indisponible");
        return;
    }
    mv *= BAT_DIVIDER_NUMERATOR;
    if (mv >= BAT_MV_FULL) g_battery_level = 8;
    else if (mv >= BAT_MV_HIGH) g_battery_level = 6;
    else if (mv >= BAT_MV_MID) g_battery_level = 4;
    else if (mv >= BAT_MV_LOW) g_battery_level = 2;
    else g_battery_level = 1;
    ESP_LOGI(TAG, "Batterie — %dmV niveau:%d/8", mv, g_battery_level);
#endif
}

#ifdef CONFIG_PROCON_BOARD_RJ45
int hardware_battery_percent(void) {
    // Le mode réglage interroge /api/live fréquemment. Limiter les lectures I2C.
    static int64_t next_sample_us;
    int64_t now = esp_timer_get_time();
    if (now >= next_sample_us) {
        battery_update();
        next_sample_us = now + 1000000;
    }
    return battery_percent;
}
#endif

// ── Callbacks hardware ────────────────────────────────────────
static void cb_buttons(void) {
    uint16_t mcp;
    bool l3, r3;
    read_phys_inputs(&mcp, &l3, &r3);
    mapping_apply(mcp, l3, r3);
}

static void cb_sticks(void) {
    int lx = hardware_adc_read_raw(ADC_LX);
    int ly = hardware_adc_read_raw(ADC_LY);
    int rx = hardware_adc_read_raw(ADC_RX);
    int ry = hardware_adc_read_raw(ADC_RY);

    uint16_t ulx = (uint16_t)lx;
    uint16_t uly = (uint16_t)ly;
    uint16_t urx = (uint16_t)rx;
    uint16_t ury = (uint16_t)ry;
    input_center_sticks(&ulx, &uly, &urx, &ury);

    mapping_apply_sticks(&ulx, &uly, &urx, &ury);
    g_sticks.lsx = ulx;
    g_sticks.lsy = uly;
    g_sticks.rsx = urx;
    g_sticks.rsy = ury;
}

// ── Init hardware ─────────────────────────────────────────────
static void hw_init(void) {
    // I2C
    i2c_master_bus_config_t bus_config = {
        .i2c_port = I2C_NUM_0,
        .sda_io_num = PIN_I2C_SDA,
        .scl_io_num = PIN_I2C_SCL,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    i2c_master_bus_handle_t bus;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &bus));
    i2c_device_config_t mcp_config = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = MCP23017_ADDR,
        .scl_speed_hz = 400000,
    };
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus, &mcp_config, &mcp_device));

    // MCP23017 : tout en entrée + pull-up
    mcp_init_inputs(mcp_device);
    uint8_t mcp_probe;
    ESP_ERROR_CHECK(read_i2c_register(mcp_device, MCP_GPIOA, &mcp_probe, 1));
    (void)mcp_probe;
    ESP_LOGI(TAG, "MCP23017 OK (addr=0x%02X)", MCP23017_ADDR);
#ifdef CONFIG_PROCON_BOARD_RJ45
    mcp_config.device_address = 0x21;
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus, &mcp_config, &mcp_extension));
    mcp_init_inputs(mcp_extension);
    mcp_config.device_address = 0x36;
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus, &mcp_config, &battery_gauge));
    ESP_ERROR_CHECK(gpio_set_direction(PIN_USB_POWER_GOOD, GPIO_MODE_INPUT));
    ESP_ERROR_CHECK(gpio_set_direction(PIN_BATTERY_CHARGING, GPIO_MODE_INPUT));
    ESP_ERROR_CHECK(gpio_set_direction(PIN_LED_BATTERY_LOW, GPIO_MODE_OUTPUT));
    gpio_set_level(PIN_LED_BATTERY_LOW, 0);
#endif

    // Clics joystick
    gpio_config_t btn_cfg = {
        .pin_bit_mask = (1ULL << PIN_LSTICK_BTN) | (1ULL << PIN_RSTICK_BTN),
        .mode         = GPIO_MODE_INPUT,
        .pull_up_en   = GPIO_PULLUP_ENABLE,
    };
    ESP_ERROR_CHECK(gpio_config(&btn_cfg));

    // LEDs
    gpio_config_t led_cfg = {
        .pin_bit_mask = (1ULL<<PIN_LED_1)|(1ULL<<PIN_LED_2)|
                        (1ULL<<PIN_LED_3)|(1ULL<<PIN_LED_4)|(1ULL<<PIN_LED_HOME),
        .mode         = GPIO_MODE_OUTPUT,
    };
    ESP_ERROR_CHECK(gpio_config(&led_cfg));

    // Vibration
    gpio_config_t vib_cfg = {
        .pin_bit_mask = 1ULL << PIN_VIBRATION,
        .mode         = GPIO_MODE_OUTPUT,
    };
    ESP_ERROR_CHECK(gpio_config(&vib_cfg));
    gpio_set_level(PIN_VIBRATION, 0);
    const esp_timer_create_args_t timer_args = {
        .callback = vibration_timeout,
        .name = "vibration",
    };
    ESP_ERROR_CHECK(esp_timer_create(&timer_args, &vibration_timer));

    // ADC joysticks et batterie (API oneshot ESP-IDF 5.x)
    adc_init();

    ESP_LOGI(TAG, "Sticks — LX:%d LY:%d RX:%d RY:%d",
             hardware_adc_read_raw(ADC_LX), hardware_adc_read_raw(ADC_LY),
             hardware_adc_read_raw(ADC_RX), hardware_adc_read_raw(ADC_RY));

    battery_update();
}

// ── Point d'entrée ────────────────────────────────────────────
void app_main(void) {
    ESP_LOGI(TAG, "====== ESP32 Pro Controller ======");

    bool config_mode = config_mode_at_boot();

    // NVS
    esp_err_t nvs_err = nvs_flash_init();
    if (nvs_err == ESP_ERR_NVS_NO_FREE_PAGES ||
        nvs_err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        nvs_err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(nvs_err);

    hw_init();
    btn_mapping_set_phys_reader(read_phys_inputs);
    mapping_load();

    input_capture_stick_centers();
    if (config_mode) {
        ESP_LOGI(TAG, "=== MODE CONFIGURATION (GPIO 16) ===");
        ESP_LOGI(TAG, "WiFi: %s / %s → http://192.168.4.1", WIFI_AP_SSID, WIFI_AP_PASS);
        leds_flash(5, 80);
        xTaskCreate(leds_config_mode_blink, "cfg_led", 2048, NULL, 1, NULL);
        web_config_run();   // ne retourne pas
        return;
    }

    ESP_LOGI(TAG, "Profil actif: %s",
             mapping_store()->names[mapping_active_index()]);
    ESP_LOGI(TAG, "Couleurs G(%02X,%02X,%02X) D(%02X,%02X,%02X) Btn(%02X,%02X,%02X)",
             COLOR_BODY_L_R, COLOR_BODY_L_G, COLOR_BODY_L_B,
             COLOR_BODY_R_R, COLOR_BODY_R_G, COLOR_BODY_R_B,
             COLOR_BTN_R,    COLOR_BTN_G,    COLOR_BTN_B);

    leds_flash(3, 120);
    settings_load();
    input_calibrate_sticks();

    g_btn_cb   = cb_buttons;
    g_stick_cb = cb_sticks;

    if (bt_start() != RB_OK) {
        ESP_LOGE(TAG, "BT start FAILED");
        return;
    }

    leds_set_player(g_settings.player_led_mask);
    led_home(true);

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(30000));
        battery_update();
    }
}
