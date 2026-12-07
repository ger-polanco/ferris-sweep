#pragma once

// Home-row mods feel depends a LOT on these:
#define TAPPING_TERM 200

// Common “home-row mods” helpers:
#define PERMISSIVE_HOLD

// Opposite hands: a home-row mod followed, within the tapping term, by a key
// on the same hand is a tap (so a fast d→c roll types "dc", not Ctrl+C).
// Same-hand mods still stack (A+F = Super+Shift), and a mod held past the
// tapping term works with either hand.
#define CHORDAL_HOLD

// Optional: makes holds register a bit more readily if you roll keys
// #define HOLD_ON_OTHER_KEY_PRESS

// Double-tap the reset button to enter the bootloader (one tap just restarts)
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET
#define RP2040_BOOTLOADER_DOUBLE_TAP_RESET_TIMEOUT 500U
