# Ferris Sweep keymap

QMK keymap for the Ferris Sweep (34 keys, `LAYOUT_split_3x5_2`).
Layers: `BASE`, `NUM`, `SYM`, `NAV`, and `FUN` (F-keys) while NUM and NAV are held together. Thumbs: Tab/NUM, Space/NAV, Backspace, Enter/SYM. Home-row mods tuned in `config.h`.

## Build & flash

```sh
qmk setup -H ~/dev/personal/qmk_firmware    # once
mkdir -p ~/dev/personal/qmk_firmware/keyboards/ferris/keymaps/geri
cp keymap.c config.h rules.mk ~/dev/personal/qmk_firmware/keyboards/ferris/keymaps/geri/
qmk compile -kb ferris/sweep -km geri       # writes ferris_sweep_geri.uf2 in qmk_firmware
```

The controllers are Boardsource Bloks (RP2040; `CONVERT_TO = blok` in `rules.mk`), so flashing means copying the `.uf2` onto the bootloader's USB drive (`RPI-RP2`). Flash each half on its own, with the cable between the halves unplugged:

1. Enter the bootloader: double-tap the reset button next to the controller, or plug in USB while holding the outer top key (`Q` left, `P` right). Confirm the half is in the bootloader (its drive shows up): `lsblk -o NAME,LABEL,SIZE | grep RPI-RP2`
2. Copy the firmware; the half restarts by itself when the copy finishes:
   ```sh
   sudo mount LABEL=RPI-RP2 /mnt
   sudo cp ~/dev/personal/qmk_firmware/ferris_sweep_geri.uf2 /mnt && sync
   sudo umount /mnt                            # may say it's already gone
   ```

Then reconnect the halves and plug USB into the left half.

## Keymap image

`keymap-drawer/draw.sh` draws `keymap.c` as one image with all layers
(`keymap-drawer/keymap.svg` and `keymap.png`), in gruvbox and FiraCode.
FUN isn't drawn as its own layer: `fun.py` shows each F-key as a purple corner
label on the NUM key it shares a position with.
Run it after every change to `keymap.c`. Nothing is flashed.
On Hyprland, `Super+/` shows the PNG in a popup (dotfiles:
`hypr/.config/hypr/scripts/keymap.sh`).

Needs `qmk` (with `qmk setup` done), `jq`, `rsvg-convert` (librsvg), and
keymap-drawer: `uv tool install keymap-drawer`.
