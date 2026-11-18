#include QMK_KEYBOARD_H
#include "swapper.h"
#include "oneshot.h"

// Control/Escape and Navigation layer tap
#define ESC_CTL LCTL_T(KC_ESC)
#define GRV_CTL LCTL_T(KC_GRV)
#define ESC_NAV LT(NAV, KC_ESC)
#define SFT_BSC MT(MOD_LSFT, KC_BSPC)

enum layer_number {
  QWERTY = 0,
  SYM,
  EXT,
  NAV,
  FUNC,
  NUM,
};

#define LA_SYM MO(SYM)
#define LA_EXT MO(EXT)
#define LA_FUN MO(FUNC)
#define LA_NUM MO(NUM)
#define TT_NUM TT(NUM)
#define TT_NAV TT(NAV)

enum keycodes {
//     // Custom oneshot mod implementation with no timers.
    OS_SFT = SAFE_RANGE,
    OS_CTL,
    OS_ALT,
    OS_CMD,

    SW_WIN,  // Switch to next window         (cmd-tab)
    SW_TAB,  // Switch to next tab            (ctrl-tab)
};

// virtual desktop navigation
#define DST_PV LCTL(KC_LEFT)
#define DST_NX LCTL(KC_RIGHT)
#define DST_1 HYPR(KC_1)
#define DST_2 HYPR(KC_2)
#define DST_3 HYPR(KC_3)

// useful shortcuts
#define KC_COPY LGUI(KC_C)
#define KC_CUT  LGUI(KC_X)
#define KC_PSTE LGUI(KC_V)
#define KC_UNDO LGUI(KC_Z)
#define KC_SALL LGUI(KC_A)
#define KC_CNCL LCTL(KC_C)
#define KC_CT_W LCTL(KC_W)
#define KC_CT_R LCTL(KC_R)
#define KC_CM_P LGUI(KC_P)
#define KC_SPTL LGUI(KC_SPC)
#define S_TAB   LSFT(KC_TAB)

// Combos
const uint16_t PROGMEM esc_combo[] = {KC_S, KC_D, COMBO_END};
const uint16_t PROGMEM tab_combo[] = {KC_D, KC_F, COMBO_END};
// same physical keys (D+F) while on the NUM layer, where they are 5 and 6
const uint16_t PROGMEM num_tab_combo[] = {KC_5, KC_6, COMBO_END};
const uint16_t PROGMEM ent_combo[] = {KC_K, KC_L, COMBO_END};
const uint16_t PROGMEM bsp_combo[] = {KC_J, KC_K, COMBO_END};
const uint16_t PROGMEM del_combo[] = {KC_RPRN, KC_UNDS, COMBO_END};
const uint16_t PROGMEM pipe_combo[] = {KC_TILD, KC_BSLS, COMBO_END};
// NAV combo disabled: FUNC layer covers most of its functionality
// const uint16_t PROGMEM nav_combo[] = {KC_A, KC_S, COMBO_END};
const uint16_t PROGMEM num_combo[] = {KC_Z, KC_X, COMBO_END};
// same physical keys (Z+X) while on the NUM layer, where they are DEL and 1
const uint16_t PROGMEM num_off_combo[] = {KC_DEL, KC_1, COMBO_END};
// media combos
const uint16_t PROGMEM mute_combo[] = {KC_VOLD, KC_VOLU, COMBO_END};
const uint16_t PROGMEM prev_combo[] = {KC_MPLY, KC_MNXT, COMBO_END};


combo_t key_combos[] = {
    COMBO(esc_combo, KC_ESC),
    COMBO(tab_combo, KC_TAB),
    COMBO(num_tab_combo, KC_TAB),
    COMBO(ent_combo, KC_ENT),
    COMBO(bsp_combo, KC_BSPC),
    COMBO(del_combo, KC_DEL),
    COMBO(pipe_combo, KC_PIPE),
    // COMBO(nav_combo, TT_NAV),
    COMBO(num_combo, TG(NUM)),
    COMBO(num_off_combo, TG(NUM)),
    COMBO(mute_combo, KC_MUTE),
    COMBO(prev_combo, KC_MPRV),
};


// Layer-restricted combos: NUM-off (DEL+1) and NUM tab (5+6) only on NUM,
// DEL (")" + "_") only on SYM
bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
    if (combo->keys == num_off_combo || combo->keys == num_tab_combo) {
        return get_highest_layer(layer_state) == NUM;
    }
    if (combo->keys == del_combo) {
        return get_highest_layer(layer_state) == SYM;
    }
    return true;
}

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

[QWERTY] = LAYOUT(
  KC_Q,   KC_W,    KC_E,    KC_R,    KC_T,          KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
  KC_A,   KC_S,    KC_D,    KC_F,    KC_G,          KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN,
  KC_Z,   KC_X,    KC_C,    KC_V,    KC_B,          KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,
                            KC_LSFT, LA_SYM,        LA_EXT,  KC_SPC
),

[SYM] = LAYOUT(
  KC_EXLM, KC_AT,   KC_LCBR, KC_RCBR, KC_PERC,      KC_CIRC, KC_LBRC, KC_RBRC, KC_DLR,  KC_DQUO,
  OS_CTL,  OS_ALT,  OS_CMD,  OS_SFT,  KC_HASH,      KC_ASTR, KC_LPRN, KC_RPRN, KC_UNDS, KC_COLN,
  KC_GRV,  KC_TILD, KC_BSLS, KC_AMPR, KC_PLUS,      KC_MINS, KC_EQL,  KC_LT,   KC_GT,   KC_QUOT,
                             KC_UNDO,  _______,      LA_EXT,  KC_SPTL
),

[EXT] = LAYOUT(
  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,         KC_6,    KC_7,    KC_8,    KC_9,    KC_0,
  XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, QK_REP,       KC_BSPC, OS_SFT,  OS_CMD,  OS_ALT,  OS_CTL,
  KC_BRID, KC_BRIU, KC_PIPE, XXXXXXX, XXXXXXX,      KC_VOLD, KC_VOLU, KC_MPLY, KC_MNXT, CW_TOGG,
                             KC_DOT,  LA_SYM,       _______, _______
),

[NAV] = LAYOUT(
  _______, _______, _______, _______, _______,      KC_HOME, DST_PV,  DST_NX,  KC_END,  _______,
  TG(NAV), _______, SW_TAB,  SW_WIN,  QK_REP,       KC_LEFT, KC_DOWN, KC_UP,   KC_RIGHT,KC_BSPC,
  _______, KC_CUT,  KC_COPY, KC_PSTE, _______,      KC_HOME, KC_PGDN, KC_PGUP, KC_END,  _______,
                             KC_BSPC, KC_DEL,       TG(NAV), XXXXXXX
),

[FUNC] = LAYOUT(
  KC_PGUP, KC_PGDN, S_TAB,   SW_WIN,  SW_TAB,       KC_HOME, DST_PV,  DST_NX,  KC_END,  KC_F12,
  OS_CTL,  OS_ALT,  OS_CMD,  OS_SFT,  QK_REP,       KC_LEFT, KC_DOWN, KC_UP,   KC_RIGHT,KC_F11,
  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,        KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,
                             XXXXXXX, _______,      _______, XXXXXXX
),

[NUM] = LAYOUT(
  KC_SLSH, KC_7,    KC_8,    KC_9,    KC_ASTR,      _______, _______, _______, _______, _______,
  KC_BSPC, KC_4,    KC_5,    KC_6,    KC_MINS,      TG(NUM), _______, _______, _______, KC_COLN,
  KC_DEL,  KC_1,    KC_2,    KC_3,    KC_PLUS,      _______, _______, _______, _______, _______,
                             KC_DOT,  KC_0,         TG(NUM), _______
)

};

bool is_oneshot_cancel_key(uint16_t keycode) {
    // LA_SYM / LA_EXT cancel oneshot mods when pressed on their own, but NOT when
    // used together to reach the FUNC tri-layer (SYM+EXT). If the other layer key
    // is already held (its layer active), we're climbing into FUNC, so let the
    // queued/held mod carry through to the next FUNC-layer key instead of cancelling.
    switch (keycode) {
    case LA_SYM:
        return !layer_state_is(EXT);
    case LA_EXT:
        return !layer_state_is(SYM);
    default:
        return false;
    }
}

bool is_oneshot_ignored_key(uint16_t keycode) {
    switch (keycode) {
    case LA_SYM:
    case LA_EXT:
    case KC_LSFT:
    case OS_SFT:
    case OS_CTL:
    case OS_ALT:
    case OS_CMD:
    case SW_WIN:
    case SW_TAB:
        return true;
    default:
        return false;
    }
}

// Swapper-specific ignored keys (excludes layer keys so releasing them closes the swapper)
bool is_swapper_ignored_key(uint16_t keycode) {
    switch (keycode) {
    case KC_LSFT:
    case S_TAB:
    case OS_SFT:
    case OS_CTL:
    case OS_ALT:
    case OS_CMD:
    case SW_WIN:
    case SW_TAB:
        return true;
    default:
        return false;
    }
}

bool sw_win_active = false;
bool sw_tab_active = false;
uint16_t sw_win_timer = 0;
uint16_t sw_tab_timer = 0;

oneshot_state os_shft_state = os_up_unqueued;
oneshot_state os_ctrl_state = os_up_unqueued;
oneshot_state os_alt_state = os_up_unqueued;
oneshot_state os_cmd_state = os_up_unqueued;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    update_swapper(
        &sw_win_active, KC_LGUI, KC_TAB, SW_WIN,
        keycode, record, &sw_win_timer
    );
    update_swapper(
        &sw_tab_active, KC_LCTL, KC_TAB, SW_TAB,
        keycode, record, &sw_tab_timer
    );

    update_oneshot(
        &os_shft_state, KC_LSFT, OS_SFT,
        keycode, record
    );
    update_oneshot(
        &os_ctrl_state, KC_LCTL, OS_CTL,
        keycode, record
    );
    update_oneshot(
        &os_alt_state, KC_LALT, OS_ALT,
        keycode, record
    );
    update_oneshot(
        &os_cmd_state, KC_LGUI, OS_CMD,
        keycode, record
    );

    // WPM is automatically tracked by QMK when WPM_ENABLE is set

    // Don't process these custom keycodes any further
    switch (keycode) {
        case SW_WIN:
        case SW_TAB:
        case OS_SFT:
        case OS_CTL:
        case OS_ALT:
        case OS_CMD:
            return false;
    }

    return true;
}

layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, SYM, EXT, FUNC);
}

void matrix_scan_user(void) {
    check_swapper_timeout(&sw_win_active, KC_LGUI, &sw_win_timer);
    check_swapper_timeout(&sw_tab_active, KC_LCTL, &sw_tab_timer);
    check_oneshot_timeout(&os_shft_state, KC_LSFT);
    check_oneshot_timeout(&os_ctrl_state, KC_LCTL);
    check_oneshot_timeout(&os_alt_state, KC_LALT);
    check_oneshot_timeout(&os_cmd_state, KC_LGUI);
}
