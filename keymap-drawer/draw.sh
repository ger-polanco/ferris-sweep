#!/usr/bin/env bash
# Draws ../keymap.c as one image with all layers: keymap.svg and keymap.png
# next to this script. Needs qmk (with qmk setup done), keymap-drawer
# (uv tool install keymap-drawer), jq and rsvg-convert.
set -euo pipefail

cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

eval "$(qmk env | grep '^QMK_HOME=')"

qmk c2json -q -kb ferris/sweep -km geri ../keymap.c -o "$tmp/keymap.json"

# keymap-drawer only recognises LT() with a layer number, not the enum name.
# Keep in step with the layers enum in keymap.c.
jq '.layers |= map(map(sub("_NUM"; "1") | sub("_SYM"; "2") | sub("_NAV"; "3") | sub("_FUN"; "4")))' \
    "$tmp/keymap.json" >"$tmp/keymap-numbered.json"

keymap -c config.yaml parse -q "$tmp/keymap-numbered.json" -c 10 \
    -l BASE NUM SYM NAV FUN -o "$tmp/keymap.yaml"

# FUN is a tri-layer (NUM + NAV); fun.py folds it into NUM as corner labels.
# Run with keymap-drawer's own Python, which has PyYAML.
"$(dirname "$(readlink -f "$(command -v keymap)")")/python" -I fun.py "$tmp/keymap.yaml"

keymap -c config.yaml draw \
    -j "$QMK_HOME/keyboards/ferris/sweep/keyboard.json" \
    "$tmp/keymap.yaml" -o keymap.svg

rsvg-convert -z 2 -b '#282828' keymap.svg -o keymap.png

echo "Wrote $(pwd)/keymap.svg and keymap.png"
