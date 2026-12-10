/*
 * btn_mapping.h — Profils : tableau physique → logique + axes sticks
 *
 * Chaque entrée physique (A, B, X…) pointe vers une touche Switch.
 * Par défaut : identité (physique A → logique A).
 */
#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "config.h"

#define MAPPING_MAGIC       0x4D415033  // "MAP3"
#define MAPPING_NAMESPACE   "mapping"
#define MAX_PROFILES        4
#define PROFILE_NAME_LEN    16
#define MAP_BTN_COUNT       18
#define MAP_HOLD_MAX_MS     1000
#define ACTION_STEPS_MAX    8
#define ACTION_BUTTON_MASK  ((1u << MAP_BTN_COUNT) - 1)

enum { ACTION_DEFAULT, ACTION_HOLD, ACTION_SEQUENCE, ACTION_TOGGLE, ACTION_RELEASE };

typedef struct {
    uint32_t keys;
    uint16_t ms;
} ActionStep;

typedef struct {
    uint8_t mode;
    uint8_t count;
    ActionStep steps[ACTION_STEPS_MAX];
} ButtonAction;

typedef struct {
    ButtonAction actions[MAP_BTN_COUNT];
    uint8_t curves[2][4][5]; // gauche, droite, haut, bas ; tout à zéro = linéaire
} AccessibilityOptions;
#define MAP_NONE            0xFF

// Index touche (physique et logique partagent les mêmes noms)
#define MAP_A       0
#define MAP_B       1
#define MAP_X       2
#define MAP_Y       3
#define MAP_L       4
#define MAP_R       5
#define MAP_ZL      6
#define MAP_ZR      7
#define MAP_MINUS   8
#define MAP_PLUS    9
#define MAP_HOME    10
#define MAP_CAPTURE 11
#define MAP_DUP     12
#define MAP_DDOWN   13
#define MAP_DLEFT   14
#define MAP_DRIGHT  15
#define MAP_L3      16
#define MAP_R3      17

// Flags axes joystick (dans BtnProfile.flags)
#define STICK_SWAP_L   (1 << 0)
#define STICK_INV_LX   (1 << 1)
#define STICK_INV_LY   (1 << 2)
#define STICK_SWAP_R   (1 << 3)
#define STICK_INV_RX   (1 << 4)
#define STICK_INV_RY   (1 << 5)

// Turbo : 2 impulsions/s → bascule toutes les 250 ms
#define TURBO_INTERVAL_MS  250

typedef struct {
    uint8_t  target[MAP_BTN_COUNT];
    uint8_t  flags;
    uint32_t turbo_mask;  // bit i = turbo actif sur touche physique i
    uint16_t hold_ms[MAP_BTN_COUNT];
} BtnProfile;

typedef struct {
    uint32_t magic;
    uint8_t  active_profile;
    uint8_t  profile_count;
    char     names[MAX_PROFILES][PROFILE_NAME_LEN];
    BtnProfile profiles[MAX_PROFILES];
    AccessibilityOptions accessibility[MAX_PROFILES];
} BtnMappingStore;

typedef void (*btn_phys_read_fn)(uint16_t *mcp, bool *l3, bool *r3);

void btn_mapping_set_phys_reader(btn_phys_read_fn fn);
void btn_mapping_read_phys(uint16_t *mcp, bool *l3, bool *r3);

bool mapping_load(void);
bool mapping_save(void);
void mapping_reset_defaults(void);

const BtnMappingStore *mapping_store(void);
const BtnProfile *mapping_active_profile(void);
uint8_t mapping_active_index(void);

bool mapping_set_active(uint8_t idx);
bool mapping_create_profile(const char *name);
bool mapping_delete_profile(uint8_t idx);
bool mapping_rename_profile(uint8_t idx, const char *name);
bool mapping_set_target(uint8_t profile, uint8_t phys, uint8_t logic);
bool mapping_set_stick_flags(uint8_t profile, uint8_t flags);
bool mapping_set_button_options(uint8_t profile, uint32_t mask, const uint16_t *hold_ms);
bool mapping_set_action(uint8_t profile, uint8_t phys, const ButtonAction *action);
bool mapping_set_curves(uint8_t profile, uint8_t stick, const uint8_t curves[4][5]);
uint16_t mapping_curve_axis(uint16_t value, const uint8_t negative[5], const uint8_t positive[5]);

uint32_t mapping_apply(uint16_t mcp_state, bool l3, bool r3);
void mapping_reset_input_state(void);
void mapping_apply_sticks(uint16_t *lsx, uint16_t *lsy, uint16_t *rsx, uint16_t *rsy);

bool mapping_phys_pressed(uint8_t phys, uint16_t mcp, bool l3, bool r3);
const char *mapping_btn_name(uint8_t idx);
