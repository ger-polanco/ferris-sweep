#include QMK_KEYBOARD_H

// Principle: a layer is held with one thumb; that hand's home row gives the
// modifiers, the other hand gives the keys. Unused keys are XXXXXXX (they do
// nothing); only the key holding the layer is _______.
enum layers {
    _BASE,
    _NUM,
    _SYM,
    _NAV,
    _FUN, // NUM + NAV held together (tri-layer, see layer_state_set_user)
};

// Home-row mods, from the outside in: GUI, Alt, Ctrl, Shift
#define HM_A   LGUI_T(KC_A)
#define HM_S   LALT_T(KC_S)
#define HM_D   LCTL_T(KC_D)
#define HM_F   LSFT_T(KC_F)

#define HM_J   RSFT_T(KC_J)
#define HM_K   RCTL_T(KC_K)
#define HM_L   RALT_T(KC_L)
#define HM_SCL RGUI_T(KC_SCLN)

// Thumbs: Tab / NUM, Space / NAV (left); Backspace, Enter / SYM (right).
// Backspace is a plain key on purpose: it's held to repeat.
#define NUM_TAB  LT(_NUM, KC_TAB)
#define NAV_SPC  LT(_NAV, KC_SPC)
#define SYM_ENT  LT(_SYM, KC_ENT)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

    /* BASE
     * Q W E R T          Y U I O P
     * A S D F G          H J K L ;     home-row mods
     * Z X C V B          N M , . /
     *       Tab Space    Bksp Enter
     */
    [_BASE] = LAYOUT_split_3x5_2(
        KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,         KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
        HM_A,    HM_S,    HM_D,    HM_F,    KC_G,         KC_H,    HM_J,    HM_K,    HM_L,    HM_SCL,
        KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,         KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,
                                   NUM_TAB, NAV_SPC,      KC_BSPC, SYM_ENT
    ),

    /* NUM (left outer thumb): numpad and arithmetic on the right.
     * Shift + digit reaches the OS untouched (Super/Alt+Shift+N), so it types
     * the US number-row symbols; ^ is Shift+6. Shift does nothing on = - .
     *  .  .  .  .  .         *  7  8  9  +
     *  G  A  C  S  .         =  4  5  6  -
     *  .  .  .  .  .         %  1  2  3  .
     *       (held) NAV→FUN   Bksp 0
     */
    [_NUM] = LAYOUT_split_3x5_2(
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      KC_ASTR, KC_7,    KC_8,    KC_9,    KC_PLUS,
        KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX,      KC_EQL,  KC_4,    KC_5,    KC_6,    KC_MINS,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      KC_PERC, KC_1,    KC_2,    KC_3,    KC_DOT,
                                   _______, MO(_NAV),     KC_BSPC, KC_0
    ),

    /* SYM (right outer thumb): symbols on the left.
     * Shift gives ~ on ` and " on '; on every other key it does nothing.
     *  !  @  #  $  &         .  .  .  .  .
     *  `  (  [  {  '         .  S  C  A  G
     *  \  )  ]  }  |         .  .  .  .  .
     *        _  Bksp         .  (held)
     */
    [_SYM] = LAYOUT_split_3x5_2(
        KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_AMPR,      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
        KC_GRV,  KC_LPRN, KC_LBRC, KC_LCBR, KC_QUOT,      XXXXXXX, KC_LSFT, KC_LCTL, KC_LALT, KC_LGUI,
        KC_BSLS, KC_RPRN, KC_RBRC, KC_RCBR, KC_PIPE,      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,
                                   KC_UNDS, KC_BSPC,      XXXXXXX, _______
    ),

    /* NAV (left inner thumb): arrows on hjkl, media above, Home/End below.
     *  .  .  .  .  .         Prev Vol- Vol+ Next Play
     *  G  A  C  S  .         ←    ↓    ↑    →    Del
     *  .  .  .  .  .         Home PgDn PgUp End  Mute
     *    NUM→FUN (held)      Bksp Esc
     */
    [_NAV] = LAYOUT_split_3x5_2(
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      KC_MPRV, KC_VOLD, KC_VOLU, KC_MNXT, KC_MPLY,
        KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX,      KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_DEL,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      KC_HOME, KC_PGDN, KC_PGUP, KC_END,  KC_MUTE,
                                   MO(_NUM), _______,     KC_BSPC, KC_ESC
    ),

    /* FUN (both left thumbs: NUM + NAV): F-keys where the digits are on NUM.
     *  .  .  .  .  .         F12 F7  F8  F9  .
     *  G  A  C  S  .         F11 F4  F5  F6  .
     *  .  .  .  .  .         F10 F1  F2  F3  .
     *    (held) (held)       .   .
     */
    [_FUN] = LAYOUT_split_3x5_2(
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      KC_F12,  KC_F7,   KC_F8,   KC_F9,   XXXXXXX,
        KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX,      KC_F11,  KC_F4,   KC_F5,   KC_F6,   XXXXXXX,
        XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      KC_F10,  KC_F1,   KC_F2,   KC_F3,   XXXXXXX,
                                   _______, _______,      XXXXXXX, XXXXXXX
    ),
};

// Holding NUM and NAV together turns on FUN.
layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, _NUM, _NAV, _FUN);
}

// Shift does nothing on symbol keys of NUM and SYM: each symbol has one key.
// Exceptions, left to the OS: ` (Shift gives ~) and ' (Shift gives "), and
// the digits (Super/Alt+Shift+N must reach the OS). Symbols that are already
// shifted keycodes (+ * % ! ( { | _ ...) need no override. Only Shift alone
// triggers these, so chords with Ctrl, Alt or Super pass through unchanged.
#define SHIFT_NOOP(key, layer) \
    ko_make_with_layers_and_negmods(MOD_MASK_SHIFT, key, key, 1 << (layer), MOD_MASK_CAG)

const key_override_t num_eql  = SHIFT_NOOP(KC_EQL,  _NUM);
const key_override_t num_mins = SHIFT_NOOP(KC_MINS, _NUM);
const key_override_t num_dot  = SHIFT_NOOP(KC_DOT,  _NUM);
const key_override_t sym_lbrc = SHIFT_NOOP(KC_LBRC, _SYM);
const key_override_t sym_rbrc = SHIFT_NOOP(KC_RBRC, _SYM);
const key_override_t sym_bsls = SHIFT_NOOP(KC_BSLS, _SYM);

const key_override_t *key_overrides[] = {
    &num_eql, &num_mins, &num_dot, &sym_lbrc, &sym_rbrc, &sym_bsls,
};
