# Friction log

Each entry: what happened, and what's known about why. The keymap review works
through this list and decides per entry whether the keymap or the setup changes.

## 2026-12-07: first test with the keymap image

Found while checking `keymap-drawer/keymap.png` against the board.

- **The board doesn't run this repo's `keymap.c`.** On NAV, the key drawn as
  `Del` (row 3, first on the right) sends `Insert`, and the key drawn as `Caps`
  (row 2, last on the right) sends `Del`. Other keys matched as far as tested.
  Not flashed on purpose: the review's first change gets flashed, and from then
  on board, repo and image agree.
- **No Backspace on NUM or SYM.** A typo while typing numbers or symbols means
  letting go of the layer to fix it.
- **NAV top row (Ctrl+Shift+Z, Ctrl+V, Ctrl+C, Ctrl+X, Ctrl+Z) is
  app-dependent.** They send exactly those chords, and each app decides what
  they mean. In a terminal `Ctrl+C` is interrupt and `Ctrl+Z` is suspend: in
  Claude Code, `Ctrl+C` clears the message and a second press exits, and
  `Ctrl+Z` / `Ctrl+Shift+Z` exit it. Copy/paste in kitty is `Ctrl+Shift+C/V`,
  and on the Mac it's Cmd. Remove them or replace them with something more
  useful.
- **Symbols are split between layers.** `-`, `=`, `+`, `*`, `/`, `^` are only on
  NUM; `|` is on no layer; `:`, `"`, `?` only via Shift on BASE.
- **Transparent keys (▽) fall through to BASE.** On SYM, pressing `Y` types `y`.
  Wanted: keys that do nothing (`XXXXXXX`) on every layer key that isn't used.
- **Shift behaviour should be deliberate.** On NUM, Shift+`=` gives `+` (the OS
  makes `+` from Shift+`=` on a US layout), but `+` already has its own key next
  to it. Every shifted result should be a conscious choice, so there's as little
  to remember as possible (QMK key overrides can change or block what Shift does
  per key).
- **Keep the principle, optimise the rest.** Home-row mods on one hand, the keys
  on the other is the design to keep; the layers built on it are a starting
  point, not final.
