#include QMK_KEYBOARD_H
#include "oled_frames.h"

enum layer_number {
  _QWERTY = 0,
  _LOWER,
  _RAISE,
  _ADJUST,
};

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

/* Source: my keymap reference page (Lily58 developer keymap).
 * EscCtl = tap for Esc, hold for Ctrl.
 * Blank key = does nothing on that layer. Blank thumb keys keep their BASE job.
 * Holding LOWER and RAISE together turns on ADJUST (see layer_state_set_user).
 */

/* BASE
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  `   |  1   |  2   |  3   |  4   |  5   |                    |  6   |  7   |  8   |  9   |  0   |  =   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * | Tab  |  Q   |  W   |  E   |  R   |  T   |                    |  Y   |  U   |  I   |  O   |  P   |  -   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |EscCtl|  A   |  S   |  D   |  F   |  G   |-------.    ,-------|  H   |  J   |  K   |  L   |  ;   |  '   |
 * |------+------+------+------+------+------|   [   |    |   ]   |------+------+------+------+------+------|
 * |LShift|  Z   |  X   |  C   |  V   |  B   |-------|    |-------|  N   |  M   |  ,   |  .   |  /   |RShift|
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *                   | Opt  | Cmd  |LOWER | /Space  /       \Enter \  |RAISE |BackSP| Cmd  |
 *                   |      |      |      |/       /         \      \ |      |      |      |
 *                   `----------------------------'           '------''--------------------'
 */
[_QWERTY] = LAYOUT(
  KC_GRV,         KC_1,       KC_2,       KC_3,       KC_4,       KC_5,                               KC_6,       KC_7,    KC_8,    KC_9,    KC_0,    KC_EQL,
  KC_TAB,         KC_Q,       KC_W,       KC_E,       KC_R,       KC_T,                               KC_Y,       KC_U,    KC_I,    KC_O,    KC_P,    KC_MINS,
  LCTL_T(KC_ESC), KC_A,       KC_S,       KC_D,       KC_F,       KC_G,                               KC_H,       KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
  KC_LSFT,        KC_Z,       KC_X,       KC_C,       KC_V,       KC_B,             KC_LBRC, KC_RBRC, KC_N,       KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
                                          KC_LALT,    KC_LGUI,    MO(_LOWER),       KC_SPC,  KC_ENT,  MO(_RAISE), KC_BSPC, KC_RGUI
),

/* LOWER (hold left thumb): navigation, edit shortcuts, media, F-keys
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |  F1  |  F2  |  F3  |  F4  |  F5  |  F6  |                    |  F7  |  F8  |  F9  | F10  | F11  | F12  |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Mute | Vol- | Vol+ | Play | Next |                    | Home | PgDn | PgUp | End  |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      | Ctrl | Opt  | Cmd  |Shift |      |-------.    ,-------| Left | Down |  Up  |Right |      |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      | Undo | Cut  | Copy |Paste | Redo |-------|    |-------|      |      |      |      |      |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *                   |      |      |LOWER | /       /       \      \  |RAISE | Del  |      |
 *                   |      |      |      |/       /         \      \ |      |      |      |
 *                   `----------------------------'           '------''--------------------'
 */
[_LOWER] = LAYOUT(
  KC_F1,          KC_F2,      KC_F3,      KC_F4,      KC_F5,      KC_F6,                              KC_F7,      KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,
  XXXXXXX,        KC_MUTE,    KC_VOLD,    KC_VOLU,    KC_MPLY,    KC_MNXT,                            KC_HOME,    KC_PGDN, KC_PGUP, KC_END,  XXXXXXX, XXXXXXX,
  XXXXXXX,        KC_LCTL,    KC_LALT,    KC_LGUI,    KC_LSFT,    XXXXXXX,                            KC_LEFT,    KC_DOWN, KC_UP,   KC_RGHT, XXXXXXX, XXXXXXX,
  XXXXXXX,        LGUI(KC_Z), LGUI(KC_X), LGUI(KC_C), LGUI(KC_V), LGUI(LSFT(KC_Z)), XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                          _______,    _______,    _______,          _______, _______, _______,    KC_DEL,  _______
),

/* RAISE (hold right thumb): symbols, brackets mirrored left/right
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * |      |      |      |      |      |      |                    |      |      |      |      |      |      |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |  !   |  @   |  #   |  $   |  %   |                    |  ^   |  &   |  *   |  ~   |  _   |  +   |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |  <   |  {   |  [   |  (   |  |   |-------.    ,-------|  \   |  )   |  ]   |  }   |  >   |  "   |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      |      |      |      |      |      |-------|    |-------|      |      |      |      |      |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *                   |      |      |LOWER | /       /       \      \  |RAISE |      |      |
 *                   |      |      |      |/       /         \      \ |      |      |      |
 *                   `----------------------------'           '------''--------------------'
 */
[_RAISE] = LAYOUT(
  XXXXXXX,        XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,                            XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  XXXXXXX,        KC_EXLM,    KC_AT,      KC_HASH,    KC_DLR,     KC_PERC,                            KC_CIRC,    KC_AMPR, KC_ASTR, KC_TILD, KC_UNDS, KC_PLUS,
  XXXXXXX,        KC_LABK,    KC_LCBR,    KC_LBRC,    KC_LPRN,    KC_PIPE,                            KC_BSLS,    KC_RPRN, KC_RBRC, KC_RCBR, KC_RABK, KC_DQUO,
  XXXXXXX,        XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,          XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                          _______,    _______,    _______,          _______, _______, _______,    _______, _______
),

/* ADJUST (hold LOWER + RAISE): firmware and screen brightness
 * ,-----------------------------------------.                    ,-----------------------------------------.
 * | Boot |      |      |      |      |      |                    |      |      |      |      |      |EEClr |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |      |      |      |      |      |                    |      |      |      |      | Bri- | Bri+ |
 * |------+------+------+------+------+------|                    |------+------+------+------+------+------|
 * |      |      |      |      |      |      |-------.    ,-------|      |      |      |      |      |      |
 * |------+------+------+------+------+------|       |    |       |------+------+------+------+------+------|
 * |      |      |      |      |      |      |-------|    |-------|      |      |      |      |      |      |
 * `-----------------------------------------/       /     \      \-----------------------------------------'
 *                   |      |      |LOWER | /       /       \      \  |RAISE |      |      |
 *                   |      |      |      |/       /         \      \ |      |      |      |
 *                   `----------------------------'           '------''--------------------'
 */
[_ADJUST] = LAYOUT(
  QK_BOOT,        XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,                            XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, EE_CLR,
  XXXXXXX,        XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,                            XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, KC_BRID, KC_BRIU,
  XXXXXXX,        XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,                            XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
  XXXXXXX,        XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,    XXXXXXX,          XXXXXXX, XXXXXXX, XXXXXXX,    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                          _______,    _______,    _______,          _______, _______, _______,    _______, _______
)
};

// clang-format on

layer_state_t layer_state_set_user(layer_state_t state) {
  return update_tri_layer_state(state, _LOWER, _RAISE, _ADJUST);
}

// SSD1306 OLED update loop, make sure to enable OLED_ENABLE=yes in rules.mk
#ifdef OLED_ENABLE

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
  return OLED_ROTATION_270; // flips the display 180 degrees
}

// When you add source files to SRC in rules.mk, you can use functions.
const char *read_layer_state(void);
const char *read_logo(void);
void set_keylog(uint16_t keycode, keyrecord_t *record);
const char *read_keylog(void);
const char *read_keylogs(void);

// const char *read_mode_icon(bool swap);
// const char *read_host_led_state(void);
// void set_timelog(void);
// const char *read_timelog(void);

bool oled_task_user(void) {
  if (is_keyboard_master()) {
    switch (get_highest_layer(layer_state)) {
    case _RAISE:
      oled_write_raw_P(high_layer, OLED_FRAME_SIZE);
      break;
    case _LOWER:
      oled_write_raw_P(low_layer, OLED_FRAME_SIZE);
      break;
    case _ADJUST:
      oled_write_raw_P(adj_layer, OLED_FRAME_SIZE);
      break;
    default:
      oled_write_raw_P(base_layer, OLED_FRAME_SIZE);
      break;
    }
    // oled_write_ln(read_layer_state(), false);
    // oled_write_ln(read_keylog(), false);
    // oled_write_ln(read_keylogs(), false);
    // oled_write_ln(read_mode_icon(keymap_config.swap_lalt_lgui), false);
    // oled_write_ln(read_host_led_state(), false);
    // oled_write_ln(read_timelog(), false);
  } else {
    if (last_input_activity_elapsed() > OLED_TIMEOUT) {
      oled_off();
      return false;
    }

    static uint8_t frame = 0;
    static uint16_t frame_timer = 0;

    if (timer_elapsed(frame_timer) > 250) {
      frame_timer = timer_read();
      frame = (frame + 1) % RIGHT_OLED_ANIMATION_FRAMES_COUNT;
    }
    oled_write_raw_P(right_oled_animation_frames[frame], OLED_FRAME_SIZE);
  }
  return false;
}
#endif // OLED_ENABLE

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  if (record->event.pressed) {
#ifdef OLED_ENABLE
    set_keylog(keycode, record);
#endif
    // set_timelog();
  }
  return true;
}
