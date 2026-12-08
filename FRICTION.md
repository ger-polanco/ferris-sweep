# Friction log

Each entry: what happened, and what's known about why. The keymap review works
through this list and decides per entry whether the keymap or the setup changes.

## 2026-12-07: first test with the keymap image

Found while checking `keymap-drawer/keymap.png` against the board. All entries
were resolved in the first review pass (flashed 2026-12-07); the rules it set
are in `CLAUDE.md` under "The keymap today".

- **The board doesn't run this repo's `keymap.c`.** On NAV, the key drawn as
  `Del` (row 3, first on the right) sends `Insert`, and the key drawn as `Caps`
  (row 2, last on the right) sends `Del`. Other keys matched as far as tested.
  Not flashed on purpose: the review's first change gets flashed, and from then
  on board, repo and image agree.
  **Resolved:** flashed. The controllers turned out to be Boardsource Bloks
  (RP2040), so the build now uses `CONVERT_TO = blok`.
- **No Backspace on NUM or SYM.** A typo while typing numbers or symbols means
  letting go of the layer to fix it.
  **Resolved:** Backspace is the inner thumb of the free hand on every layer.
- **NAV top row (Ctrl+Shift+Z, Ctrl+V, Ctrl+C, Ctrl+X, Ctrl+Z) is
  app-dependent.** They send exactly those chords, and each app decides what
  they mean. In a terminal `Ctrl+C` is interrupt and `Ctrl+Z` is suspend: in
  Claude Code, `Ctrl+C` clears the message and a second press exits, and
  `Ctrl+Z` / `Ctrl+Shift+Z` exit it. Copy/paste in kitty is `Ctrl+Shift+C/V`,
  and on the Mac it's Cmd. Remove them or replace them with something more
  useful.
  **Resolved:** replaced by media keys (Prev, Vol-, Vol+, Next, Play).
- **Symbols are split between layers.** `-`, `=`, `+`, `*`, `/`, `^` are only on
  NUM; `|` is on no layer; `:`, `"`, `?` only via Shift on BASE.
  **Resolved:** SYM has every symbol except arithmetic (`* = % + - .`, on NUM)
  and the ones BASE types with Shift (`: < > ?`). `|` has its own key, `"` is
  Shift+`'`, `^` is Shift+`6`.
- **Transparent keys (▽) fall through to BASE.** On SYM, pressing `Y` types `y`.
  Wanted: keys that do nothing (`XXXXXXX`) on every layer key that isn't used.
  **Resolved:** every unused key is `XXXXXXX`.
- **Shift behaviour should be deliberate.** On NUM, Shift+`=` gives `+` (the OS
  makes `+` from Shift+`=` on a US layout), but `+` already has its own key next
  to it. Every shifted result should be a conscious choice, so there's as little
  to remember as possible (QMK key overrides can change or block what Shift does
  per key).
  **Resolved:** Shift does nothing on symbol keys (key overrides), except
  `` ` ``→`~`, `'`→`"` and the digits.
- **Keep the principle, optimise the rest.** Home-row mods on one hand, the keys
  on the other is the design to keep; the layers built on it are a starting
  point, not final.
  **Resolved:** kept on every layer, including the new FUN layer.

## 2026-12-07: after flashing

- **Prev, Next and Play do nothing.** The board sends them (kitty prints them as
  `57436u`, `57435u`, `57428u`), but Hyprland has no bind for them, and Spotify
  on Wayland only reacts over MPRIS. Setup change: binds in `keybinds.lua`
  (for example with `playerctl`).
  **Resolved:** bound to `playerctl` in dotfiles.
- **Ctrl+C by accident.** Rolling `d`→`c` fast (`D` is the home-row Ctrl, `C`
  is right below it) sends Ctrl+C, which clears the message in Claude Code.
  Claude Code can't rebind Ctrl+C (hardcoded).
  **Resolved:** `CHORDAL_HOLD` in `config.h` enforces opposite hands: a
  home-row mod plus a key on the same hand, within the tapping term, is a tap.
- **The `Super+/` popup is too small to read** with five layers in the image.
  **Resolved:** the image folds FUN into NUM (each F-key as a purple corner
  label on its NUM key), so it's back to four layers in a 2×2 grid.

## 2026-12-07: daily use

- **Enter by accident sends half-written messages.** SYM is held on the Enter
  thumb key (`SYM_ENT`), and reaching for SYM sometimes sends Enter instead.
  In Claude Code that submits the message mid-sentence: four times in one
  session, three of them right at a symbol (`[(`, `( @`, `` @` ``). Not known
  yet whether it's habit (still getting used to the layout) or the hold
  timing (tap released within the tapping term); watch whether it keeps
  happening.

## 2026-12-08: daily use

- **Home-row mods misfire in both directions.**
  - *Unwanted mod:* typing `sh` (in "should", for example) often sends
    Alt+`h`, which tmux binds (previous window).
  - *Missing mod:* `f` held for Shift+`i` (to type `I`) often types `fi`
    instead. It happens with Shift on `F` in general, not only with `i`.

  Probably the hold timing: `S` and `F` are on the left hand and `h`/`i` on the
  right, so `CHORDAL_HOLD` doesn't apply, and `PERMISSIVE_HOLD` decides. With
  it, a roll where `h` is released while `s` is still down counts as a hold
  (Alt+`h`), and releasing `f` before `i` within the 200 ms tapping term
  counts as a tap (`fi`). Not confirmed yet.
