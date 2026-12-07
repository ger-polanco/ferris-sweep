# Ferris Sweep keymap

QMK keymap for the Ferris Sweep (34 keys, `LAYOUT_split_3x5_2`).
Layers: `BASE`, `NUM`, `SYM`, `NAV`. Thumbs: Tab/NUM, Space/NAV, Enter/SYM. Home-row mods tuned in `config.h`.

## Build & flash

```sh
qmk setup -H ~/dev/personal/qmk_firmware    # once
mkdir -p ~/dev/personal/qmk_firmware/keyboards/ferris/keymaps/geri
cp keymap.c config.h rules.mk ~/dev/personal/qmk_firmware/keyboards/ferris/keymaps/geri/
qmk flash -kb ferris/sweep -km geri         # repeat for each half if needed
```

## Keymap image

`keymap-drawer/draw.sh` draws `keymap.c` as one image with all layers
(`keymap-drawer/keymap.svg` and `keymap.png`), in gruvbox and FiraCode.
Run it after every change to `keymap.c`. Nothing is flashed.
On Hyprland, `Super+/` shows the PNG in a popup (dotfiles:
`hypr/.config/hypr/scripts/keymap.sh`).

Needs `qmk` (with `qmk setup` done), `jq`, `rsvg-convert` (librsvg), and
keymap-drawer: `uv tool install keymap-drawer`.
