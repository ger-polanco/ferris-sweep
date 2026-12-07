# Ferris Sweep: context for Claude sessions

## The situation

- This keymap is meant to become the **daily keyboard** on the Linux PC (Arch + Hyprland) and the **work Mac**.
- As of December 2026 it isn't in daily use yet. The daily keyboard is still an 85% board (Keychron Q1), on purpose: the Linux setup was rebuilt from scratch first, so the owner isn't learning a new setup and a new layered layout at the same time.
- Windows on the PC is for gaming and keeps the 85% board. Don't optimise for Windows.
- Expect changes in **both directions**: the keymap adapts to the setup's keybinds, and some setup keybinds may move to suit the Sweep. When they conflict, propose options and let the owner decide.

## The setup this keymap has to drive

Source of truth: the dotfiles repo (`~/dev/personal/dotfiles`). Read its READMEs (`README.md`, `tmux/README.md`, `nvim/README.md`) and `hypr/.config/hypr/modules/keybinds.lua` before changing anything here, because the summary below can go stale.

Key layers, one modifier per owner, and `hjkl` means the same direction everywhere:

| Modifier | Owner | Most used keys (as of December 2026) |
|---|---|---|
| `Super` | Hyprland | `Enter` terminal, `\` Firefox, `M` Spotify, `D` Discord, `Q` close, `F` fullscreen, `O` flip columns/rows, `hjkl` focus, `Shift+hjkl` move window, `1–0` workspace, `Shift+1–0` send window, `N` dismiss notification, `S` screenshot. `Backspace` opens Firefox (added for the Sweep) |
| `Alt` | tmux | `Enter` main session, `M` monitor, `F` project picker, `1–9` project slots, `Tab` slot list, `N` new window, `R` rename, `h`/`l` previous/next window, `Shift+h`/`Shift+l` move window, `Shift+1–9` window N, `G` lazygit, `V` copy mode, `Space` prefix |
| `Space` (leader) | Neovim | `ff` files, `fs` text, `a`/`Tab`/`1–5` harpoon, `g*` git, `-` oil |
| `Ctrl` | native | vim, the shell, fzf (`Ctrl-R`, `Ctrl-T`), `Ctrl+hjkl` between Neovim splits |

Shell and editors use **vi mode**, so `Esc` is constant.

Chords this keymap must make comfortable:

- **`Super`/`Alt` + digit and `Super`/`Alt` + `Shift` + digit:** workspaces, tmux slots and windows. Digits live on `NUM`, so the modifier has to be held on the other hand.
- **`Super`/`Alt`/`Ctrl` + `hjkl`.**
- **`Esc`.**

## The keymap today

- QMK, `LAYOUT_split_3x5_2`, four layers: `BASE`, `NUM`, `SYM`, `NAV`.
- Home-row mods, in the order GUI/Alt/Ctrl/Shift from the outside in: `A S D F` and `; L K J`.
- Thumbs: `Tab`/`NUM`, `Space`/`NAV`, `Backspace`, `Enter`/`SYM`.
- No combos, tap dance or key overrides yet (`rules.mk`).

### Gaps noticed on a first read (not fixed yet)

- **`Esc` is only on `NAV`** (right thumb). Vim and the vi-mode shell use it constantly.
- **No `|` (pipe)** on any layer.
- **No F-keys and no media keys.**
- **The board doesn't run this `keymap.c`.** Checked 2026-12-07: on NAV, the code's `Del` (row 3) is `Insert` on the board and the code's `Caps` (row 2) is `Del`. See `FRICTION.md`.
- **Mac:** `GUI` is Cmd there and `Ctrl` stays Ctrl. The `COPY`/`PASTE`/`UNDO` macros on `NAV` send Ctrl, which is wrong on macOS.

### How the review happens

Frictions go into `FRICTION.md` as they happen; the review works through that log, deciding per issue whether the keymap or the setup should change.

Changed on 2026-12-07: the first test with the keymap image (`keymap-drawer/`) already found structural problems, and the owner doesn't remember the old layout, so learning it as-is first would mean learning twice. The plan is now:

1. **First review pass**, done together with the owner: fix the structural entries in `FRICTION.md`, keeping the principle of home-row mods on one hand and the keys on the other. Flash the result, so board, repo and image agree.
2. **Daily use**, logging every new friction in `FRICTION.md`.
3. **Later passes** work from the log. Usage questions (which symbols are reached for most, for example) wait for this real use.

The Mac side comes after. Redraw the image with `keymap-drawer/draw.sh` after every keymap change.

## Build and flash

See `README.md`. The keymap folder name in `qmk_firmware` is `geri`.
