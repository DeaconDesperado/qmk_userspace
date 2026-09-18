// Copyright 2026 deacondesperado
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

enum layers {
    _BASE,
    _FN1,
    _FN2,
    _NAV,
};

enum custom_keycodes {
    NAV_THUMB = SAFE_RANGE,
};

#define NAV_THUMB_MODS (MOD_BIT(KC_LCTL) | MOD_BIT(KC_LALT))

static bool     nav_thumb_down;
static bool     nav_thumb_interrupted;
static uint16_t nav_thumb_timer;

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /*
     * Base Layer
     *
     * ,-------.  ,--------------------------------------------.           ,--------------------------------------------.  ,-------.
     * |  ` ~  |  |  1  |  2  |  3  |  4  |  5  |  6  |       |  7  |  8  |  9  |  0  |  -  |  =  | Backsp |  | Home  |
     * |-------|  |-----+-----+-----+-----+-----+-----|       |-----+-----+-----+-----+-----+-----+--------|  |-------|
     * |       |  | Tab   |  Q  |  W  |  E  |  R  |  T  |       |  Y  |  U  |  I  |  O  |  P  |  [  |  ]  | \  |  | PgUp  |
     * |       |  |-------+-----+-----+-----+-----+-----|       |-----+-----+-----+-----+-----+-----+--------|  |-------|
     * |       |  | Esc     |  A  |  S  |  D  |  F  |  G  |       |  H  |  J  |  K  |  L  |  ;  |  '  |  Enter |  | PgDn  |
     * |       |  |---------+-----+-----+-----+-----+-----|       |-----+-----+-----+-----+-----+-----------+--|  |       |
     * |       |  | LShift    |  Z  |  X  |  C  |  V  |  B  | FN1 |  N  |  M  |  ,  |  .  |  /  | RShift  |Up|  |       |
     *  `------'  `-----------+-----+-----+-----+-----+-----|-----|-----+-----+-----+-----+-----------+--+--+--'  `-------'
     *                        | LCtl  | LAlt  |  LGui   | Nav | Space       | FN2   |            |Lf|Dn|Rt|
     *                        `-------+-------+---------+-----+-------------+-------'            `--+--+--'
     */
    [_BASE] = LAYOUT(
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,       KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSPC, KC_HOME,
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC, KC_RBRC, KC_BSLS, KC_PGUP,
        KC_ESC,  KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,          KC_ENT,  KC_PGDN,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    MO(_FN1),  KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT, KC_UP,
        KC_LCTL,          KC_LALT, KC_LGUI,          NAV_THUMB,           KC_SPC,           MO(_FN2),                  KC_LEFT, KC_DOWN, KC_RGHT
    ),

    /*
     * FN1 Layer (MO(1) — center key between split)
     *
     * RGB controls, F-keys, media, QK_BOOT
     * Vial macros converted:
     *   MACRO(1) = Cmd+W  -> LGUI(KC_W)
     */
    [_FN1] = LAYOUT(
        QK_GESC, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,     KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  QK_BOOT, KC_END,
        _______, KC_GRV,  RM_TOGG, RM_HUEU, RM_HUED, RM_SATU,            RM_SATD, RM_VALU, RM_VALD, _______, KC_PSCR, KC_SCRL, KC_PAUS, QK_BOOT, KC_PGUP,
        CTL_T(KC_CAPS), RM_SPDU, RM_SPDD, _______, KC_F, RM_NEXT,        LGUI(KC_W), _______, _______, _______, _______, _______,         KC_NO,   KC_PGDN,
        KC_LSFT, BL_ON,   _______, _______, _______, KC_SLEP, _______,    _______, _______, _______, _______, _______, KC_VOLU, KC_MUTE,
        _______,          _______, _______,          _______,              _______,          _______,                    KC_MPRV, KC_VOLD, KC_MNXT
    ),

    /*
     * FN2 Layer (MO(2) — right of space bar)
     *
     * Vial macros converted:
     *   MACRO(2) = Shift+F8      -> LSFT(KC_F8)   (L position)
     *   MACRO(3) = Cmd+RAlt+R    -> LGUI(RALT(KC_R)) (RShift position)
     *   MACRO(4) = RCmd+F2       -> RGUI(KC_F2)   (Enter position)
     */
    [_FN2] = LAYOUT(
        _______, _______, _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,             _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,             _______, _______, _______,  LSFT(KC_F8), _______, _______,    RGUI(KC_F2), _______,
        _______, _______, _______, _______, _______, _______, _______,    _______, _______, KC_F7,   KC_F8,   _______, LGUI(RALT(KC_R)), _______,
        _______,          _______, _______,          _______,             _______,          _______,                    _______, _______, _______
    ),

    /*
     * One-shot Zellij navigation layer
     *
     * Tap NAV_THUMB, then use H/L for tabs or K/J for panes.
     * The keycodes preserve the bindings in the existing Zellij config.
     */
    [_NAV] = LAYOUT(
        _______, _______, _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,             _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,             KC_END,   KC_PGDN, KC_PGUP, KC_HOME, _______, _______,    _______, _______,
        _______, _______, _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______, _______, _______,
        _______,          _______, _______,          _______,             _______,          _______,                    _______, _______, _______
    ),
};
// clang-format on

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (nav_thumb_down && keycode != NAV_THUMB && record->event.pressed) {
        nav_thumb_interrupted = true;
    }

    if (keycode == NAV_THUMB) {
        if (record->event.pressed) {
            nav_thumb_down        = true;
            nav_thumb_interrupted = false;
            nav_thumb_timer       = timer_read();

            // Preserve the original Ctrl+Alt behavior without delaying chords.
            register_mods(NAV_THUMB_MODS);
        } else {
            unregister_mods(NAV_THUMB_MODS);

            bool was_tap = !nav_thumb_interrupted && timer_elapsed(nav_thumb_timer) < TAPPING_TERM;
            nav_thumb_down = false;

            if (was_tap) {
                set_oneshot_layer(_NAV, ONESHOT_START);
                clear_oneshot_layer_state(ONESHOT_PRESSED);
            }
        }
        return false;
    }

    return true;
}
