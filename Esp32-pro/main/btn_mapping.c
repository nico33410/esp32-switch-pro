/*
 * btn_mapping.c — Tableau physique → logique et persistance NVS
 */
#include "btn_mapping.h"
#include "bt_types.h"

#include "nvs.h"
#include "esp_timer.h"
#include <stddef.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>

static const char *TAG = "mapping";

static BtnMappingStore g_store;

// Format MAP2 conservé pour la migration des profils déjà en flash.
typedef struct {
    uint8_t target[MAP_BTN_COUNT];
    uint8_t flags;
    uint32_t turbo_mask;
} LegacyBtnProfile;

typedef struct {
    uint32_t magic;
    uint8_t active_profile;
    uint8_t profile_count;
    char names[MAX_PROFILES][PROFILE_NAME_LEN];
    LegacyBtnProfile profiles[MAX_PROFILES];
} LegacyBtnMappingStore;
static btn_phys_read_fn g_phys_read = NULL;

static const char *BTN_NAMES[MAP_BTN_COUNT] = {
    "A", "B", "X", "Y", "L", "R", "ZL", "ZR",
    "-", "+", "Home", "Capture",
    "D-Pad Haut", "D-Pad Bas", "D-Pad Gauche", "D-Pad Droite",
    "L3", "R3"
};

// Bit MCP23017 pour chaque touche physique 0..15
static const uint8_t PHYS_MCP_BIT[16] = {
    BTN_A, BTN_B, BTN_X, BTN_Y, BTN_L, BTN_R, BTN_ZL, BTN_ZR,
    BTN_MINUS, BTN_PLUS, BTN_HOME, BTN_CAPTURE,
    BTN_DPAD_UP, BTN_DPAD_DOWN, BTN_DPAD_LEFT, BTN_DPAD_RIGHT,
};

static void profile_set_defaults(BtnProfile *p) {
    for (int i = 0; i < MAP_BTN_COUNT; i++)
        p->target[i] = (uint8_t)i;
    p->flags = 0;
    p->turbo_mask = 0;
}

void mapping_reset_defaults(void) {
    memset(&g_store, 0, sizeof(g_store));
    g_store.magic = MAPPING_MAGIC;
    g_store.active_profile = 0;
    g_store.profile_count = 1;
    strncpy(g_store.names[0], "Défaut", PROFILE_NAME_LEN - 1);
    profile_set_defaults(&g_store.profiles[0]);
}

void btn_mapping_set_phys_reader(btn_phys_read_fn fn) {
    g_phys_read = fn;
}

void btn_mapping_read_phys(uint16_t *mcp, bool *l3, bool *r3) {
    if (g_phys_read)
        g_phys_read(mcp, l3, r3);
    else {
        *mcp = 0;
        *l3 = false;
        *r3 = false;
    }
}

bool mapping_load(void) {
    nvs_handle_t h;
    if (nvs_open(MAPPING_NAMESPACE, NVS_READWRITE, &h) != ESP_OK) {
        ESP_LOGE(TAG, "NVS open failed");
        mapping_reset_defaults();
        return mapping_save();
    }

    size_t sz = sizeof(g_store);
    esp_err_t err = nvs_get_blob(h, "store", &g_store, &sz);
    if (err == ESP_OK && sz == sizeof(LegacyBtnMappingStore)) {
        LegacyBtnMappingStore old;
        memcpy(&old, &g_store, sizeof(old));
        if (old.magic == 0x4D415032 && old.profile_count >= 1 &&
            old.profile_count <= MAX_PROFILES && old.active_profile < old.profile_count) {
            nvs_close(h);
            memset(&g_store, 0, sizeof(g_store));
            g_store.magic = MAPPING_MAGIC;
            g_store.active_profile = old.active_profile;
            g_store.profile_count = old.profile_count;
            memcpy(g_store.names, old.names, sizeof(old.names));
            for (int i = 0; i < old.profile_count; i++) {
                BtnProfile *p = &g_store.profiles[i];
                memcpy(p->target, old.profiles[i].target, sizeof(p->target));
                p->flags = old.profiles[i].flags;
                p->turbo_mask = old.profiles[i].turbo_mask;
            }
            return mapping_save();
        }
    }
    nvs_close(h);

    if (err == ESP_OK && (sz == sizeof(g_store) ||
        sz == offsetof(BtnMappingStore, accessibility)) && g_store.magic == MAPPING_MAGIC &&
        g_store.profile_count >= 1 && g_store.profile_count <= MAX_PROFILES &&
        g_store.active_profile < g_store.profile_count) {
        ESP_LOGI(TAG, "Mapping OK — profil actif: %s",
                 g_store.names[g_store.active_profile]);
        return true;
    }

    ESP_LOGI(TAG, "Mapping invalide, défauts appliqués");
    mapping_reset_defaults();
    return mapping_save();
}

bool mapping_save(void) {
    nvs_handle_t h;
    if (nvs_open(MAPPING_NAMESPACE, NVS_READWRITE, &h) != ESP_OK)
        return false;
    esp_err_t err = nvs_set_blob(h, "store", &g_store, sizeof(g_store));
    if (err == ESP_OK) err = nvs_commit(h);
    nvs_close(h);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Mapping NVS: %s", esp_err_to_name(err));
        return false;
    }
    mapping_reset_input_state();
    ESP_LOGI(TAG, "Mapping saved");
    return true;
}

const BtnMappingStore *mapping_store(void) {
    return &g_store;
}

const BtnProfile *mapping_active_profile(void) {
    return &g_store.profiles[g_store.active_profile];
}

uint8_t mapping_active_index(void) {
    return g_store.active_profile;
}

bool mapping_set_active(uint8_t idx) {
    if (idx >= g_store.profile_count) return false;
    g_store.active_profile = idx;
    return mapping_save();
}

bool mapping_create_profile(const char *name) {
    if (g_store.profile_count >= MAX_PROFILES || !name || !name[0])
        return false;

    uint8_t idx = g_store.profile_count;
    memcpy(&g_store.profiles[idx], &g_store.profiles[g_store.active_profile],
           sizeof(BtnProfile));
    g_store.accessibility[idx] = g_store.accessibility[g_store.active_profile];
    strncpy(g_store.names[idx], name, PROFILE_NAME_LEN - 1);
    g_store.names[idx][PROFILE_NAME_LEN - 1] = '\0';
    g_store.profile_count++;
    g_store.active_profile = idx;
    return mapping_save();
}

bool mapping_delete_profile(uint8_t idx) {
    if (g_store.profile_count <= 1 || idx >= g_store.profile_count)
        return false;

    for (uint8_t i = idx; i < g_store.profile_count - 1; i++) {
        g_store.profiles[i] = g_store.profiles[i + 1];
        g_store.accessibility[i] = g_store.accessibility[i + 1];
        strncpy(g_store.names[i], g_store.names[i + 1], PROFILE_NAME_LEN);
    }
    g_store.profile_count--;
    if (g_store.active_profile >= g_store.profile_count)
        g_store.active_profile = g_store.profile_count - 1;
    return mapping_save();
}

bool mapping_rename_profile(uint8_t idx, const char *name) {
    if (idx >= g_store.profile_count || !name || !name[0])
        return false;
    strncpy(g_store.names[idx], name, PROFILE_NAME_LEN - 1);
    g_store.names[idx][PROFILE_NAME_LEN - 1] = '\0';
    return mapping_save();
}

bool mapping_set_target(uint8_t profile, uint8_t phys, uint8_t logic) {
    if (profile >= g_store.profile_count || phys >= MAP_BTN_COUNT)
        return false;
    if (logic != MAP_NONE && logic >= MAP_BTN_COUNT)
        return false;

    BtnProfile *p = &g_store.profiles[profile];
    uint8_t prev = p->target[phys];

    if (logic != MAP_NONE) {
        for (int i = 0; i < MAP_BTN_COUNT; i++) {
            if (i != (int)phys && p->target[i] == logic) {
                p->target[i] = prev;
                break;
            }
        }
    }
    p->target[phys] = logic;
    return mapping_save();
}

bool mapping_set_stick_flags(uint8_t profile, uint8_t flags) {
    if (profile >= g_store.profile_count) return false;
    g_store.profiles[profile].flags = flags & 0x3F;
    return mapping_save();
}

bool mapping_set_button_options(uint8_t profile, uint32_t mask, const uint16_t *hold_ms) {
    if (profile >= g_store.profile_count) return false;
    BtnProfile *p = &g_store.profiles[profile];
    BtnProfile previous = *p;
    p->turbo_mask = mask & ((1u << MAP_BTN_COUNT) - 1);
    if (hold_ms) memcpy(p->hold_ms, hold_ms, sizeof(p->hold_ms));
    if (mapping_save()) return true;
    *p = previous;
    return false;
}

bool mapping_phys_pressed(uint8_t phys, uint16_t mcp, bool l3, bool r3) {
    if (phys < 16) return (mcp >> PHYS_MCP_BIT[phys]) & 1;
    if (phys == MAP_L3) return l3;
    if (phys == MAP_R3) return r3;
    return false;
}

bool mapping_set_action(uint8_t profile, uint8_t phys, const ButtonAction *action) {
    if (profile >= g_store.profile_count || phys >= MAP_BTN_COUNT) return false;
    ButtonAction *slot = &g_store.accessibility[profile].actions[phys];
    ButtonAction previous = *slot;
    *slot = *action;
    if (mapping_save()) return true;
    *slot = previous;
    return false;
}

bool mapping_set_curves(uint8_t profile, uint8_t stick, const uint8_t curves[4][5]) {
    if (profile >= g_store.profile_count || stick >= 2) return false;
    uint8_t (*slot)[5] = g_store.accessibility[profile].curves[stick];
    uint8_t previous[4][5];
    memcpy(previous, slot, sizeof(previous));
    memcpy(slot, curves, sizeof(previous));
    if (mapping_save()) return true;
    memcpy(slot, previous, sizeof(previous));
    return false;
}

static void set_logic_field(uint8_t logic, uint8_t val) {
    switch (logic) {
    case MAP_A:      g_buttons.btn_a = val; break;
    case MAP_B:      g_buttons.btn_b = val; break;
    case MAP_X:      g_buttons.btn_x = val; break;
    case MAP_Y:      g_buttons.btn_y = val; break;
    case MAP_L:      g_buttons.btn_l = val; break;
    case MAP_R:      g_buttons.btn_r = val; break;
    case MAP_ZL:     g_buttons.btn_zl = val; break;
    case MAP_ZR:     g_buttons.btn_zr = val; break;
    case MAP_MINUS:  g_buttons.btn_minus = val; break;
    case MAP_PLUS:   g_buttons.btn_plus = val; break;
    case MAP_HOME:   g_buttons.btn_home = val; break;
    case MAP_CAPTURE: g_buttons.btn_capture = val; break;
    case MAP_DUP:    g_buttons.d_up = val; break;
    case MAP_DDOWN:  g_buttons.d_down = val; break;
    case MAP_DLEFT:  g_buttons.d_left = val; break;
    case MAP_DRIGHT: g_buttons.d_right = val; break;
    case MAP_L3:     g_buttons.sb_left = val; break;
    case MAP_R3:     g_buttons.sb_right = val; break;
    }
}

static struct {
    uint32_t turbo_next_ms[MAP_BTN_COUNT];
    uint8_t turbo_out[MAP_BTN_COUNT];
    uint32_t pending_mask;
    int64_t press_us[MAP_BTN_COUNT];
    uint32_t qualified;
    uint32_t latched;
    uint8_t stage[MAP_BTN_COUNT];
    int64_t deadline[MAP_BTN_COUNT];
} input_state;

void mapping_reset_input_state(void) {
    memset(&input_state, 0, sizeof(input_state));
}

uint32_t mapping_apply(uint16_t mcp_state, bool l3, bool r3) {
    const BtnProfile *p = &g_store.profiles[g_store.active_profile];
    const ButtonAction *actions = g_store.accessibility[g_store.active_profile].actions;
    uint32_t output = 0, automatic = 0;
    bool cancel = false;
    int64_t now_us = -1;
    uint32_t now = xTaskGetTickCount() * portTICK_PERIOD_MS;

    memset(&g_buttons, 0, sizeof(g_buttons));

    for (int phys = 0; phys < MAP_BTN_COUNT; phys++) {
        uint8_t logic = p->target[phys];
        const ButtonAction *action = &actions[phys];
        if (logic == MAP_NONE && action->mode == ACTION_DEFAULT) continue;

        bool held = mapping_phys_pressed(phys, mcp_state, l3, r3);
        if (p->hold_ms[phys] != 0) {
            uint32_t bit = 1u << phys;
            if (!held) {
                input_state.pending_mask &= ~bit;
            } else {
                if (now_us < 0) now_us = esp_timer_get_time();
                if (!(input_state.pending_mask & bit)) {
                    input_state.press_us[phys] = now_us;
                    input_state.pending_mask |= bit;
                }
                held = now_us - input_state.press_us[phys] >= p->hold_ms[phys] * 1000;
            }
        }
        uint32_t bit = 1u << phys;
        bool edge = held && !(input_state.qualified & bit);
        if (held) input_state.qualified |= bit;
        else input_state.qualified &= ~bit;
        if (action->mode == ACTION_RELEASE) {
            cancel |= edge;
            continue;
        }
        if (action->mode == ACTION_TOGGLE) {
            if (edge) input_state.latched ^= bit;
            if (input_state.latched & bit) automatic |= action->steps[0].keys;
            continue;
        }
        if (action->mode == ACTION_SEQUENCE) {
            uint8_t stage = input_state.stage[phys];
            if (now_us < 0 && (edge || stage)) now_us = esp_timer_get_time();
            if (edge && !stage && action->count) {
                stage = 1;
                input_state.deadline[phys] = now_us + action->steps[0].ms * 1000;
            } else if (stage && now_us >= input_state.deadline[phys]) {
                if (stage >= action->count) stage = 0;
                else {
                    input_state.deadline[phys] = now_us + action->steps[stage].ms * 1000;
                    stage++;
                }
            }
            input_state.stage[phys] = stage;
            if (stage) automatic |= action->steps[stage - 1].keys;
            continue;
        }
        bool out;

        if (!held) {
            input_state.turbo_next_ms[phys] = 0;
            input_state.turbo_out[phys] = 0;
            out = false;
        } else if ((p->turbo_mask >> phys) & 1) {
            if (input_state.turbo_next_ms[phys] == 0) {
                input_state.turbo_out[phys] = 1;
                input_state.turbo_next_ms[phys] = now + TURBO_INTERVAL_MS;
            } else if ((int32_t)(now - input_state.turbo_next_ms[phys]) >= 0) {
                input_state.turbo_out[phys] ^= 1;
                input_state.turbo_next_ms[phys] = now + TURBO_INTERVAL_MS;
            }
            out = input_state.turbo_out[phys];
        } else {
            out = true;
        }

        if (out) output |= action->mode == ACTION_HOLD ?
                           action->steps[0].keys : 1u << logic;
    }
    if (cancel) {
        input_state.latched = 0;
        memset(input_state.stage, 0, sizeof(input_state.stage));
    } else output |= automatic;
    for (uint32_t remaining = output; remaining; remaining &= remaining - 1) {
        unsigned key = __builtin_ctz(remaining);
        set_logic_field(key, 1);
    }
    return output;
}

static uint16_t mapping_curve_axis(uint16_t value, const uint8_t negative[5],
                                   const uint8_t positive[5]) {
    int delta = value - 2048;
    int span = delta < 0 ? 2048 : 2047;
    const uint8_t *curve = delta < 0 ? negative : positive;
    if (!curve[4]) return value;
    int position = (delta < 0 ? -delta : delta) * 100;
    int magnitude = span;
    if (position <= curve[0] * span) magnitude = 0;
    else for (int i = 1; i < 5; i++) {
        if (position <= curve[i] * span) {
            magnitude = ((i - 1) * span +
                (position - curve[i - 1] * span) / (curve[i] - curve[i - 1])) / 4;
            break;
        }
    }
    return 2048 + (delta < 0 ? -magnitude : magnitude);
}

void mapping_apply_sticks(uint16_t *lsx, uint16_t *lsy, uint16_t *rsx, uint16_t *rsy) {
    const BtnProfile *p = &g_store.profiles[g_store.active_profile];
    int lx = (int)*lsx, ly = (int)*lsy, rx = (int)*rsx, ry = (int)*rsy;

    if (p->flags & STICK_SWAP_L)   { int t = lx; lx = ly; ly = t; }
    if (p->flags & STICK_INV_LX)   lx = 4095 - lx;
    if (p->flags & STICK_INV_LY)   ly = 4095 - ly;
    if (p->flags & STICK_SWAP_R)   { int t = rx; rx = ry; ry = t; }
    if (p->flags & STICK_INV_RX)   rx = 4095 - rx;
    if (p->flags & STICK_INV_RY)   ry = 4095 - ry;

    const AccessibilityOptions *a = &g_store.accessibility[g_store.active_profile];
    *lsx = mapping_curve_axis(lx, a->curves[0][0], a->curves[0][1]);
    *lsy = mapping_curve_axis(ly, a->curves[0][3], a->curves[0][2]);
    *rsx = mapping_curve_axis(rx, a->curves[1][0], a->curves[1][1]);
    *rsy = mapping_curve_axis(ry, a->curves[1][3], a->curves[1][2]);
}

const char *mapping_btn_name(uint8_t idx) {
    return (idx < MAP_BTN_COUNT) ? BTN_NAMES[idx] : "?";
}
