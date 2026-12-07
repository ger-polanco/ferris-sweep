# FUN (NUM + NAV held together, a tri-layer) puts each F-key on a NUM key:
# F<n> on digit n, F10-F12 on the inner column. Rather than drawing a fifth
# layer, this folds FUN into NUM as a corner label on each key (styled in
# config.yaml) and drops the FUN layer from the image. Used by draw.sh.
import sys

import yaml

path = sys.argv[1]
km = yaml.safe_load(open(path))
layers = km["layers"]
fun = layers.pop("FUN")
num = layers["NUM"]


def legend(key):
    return key if isinstance(key, str) else key.get("t", "")


for r, row in enumerate(fun):
    for c, key in enumerate(row):
        f = legend(key)
        if not f.startswith("F"):
            continue
        n = num[r][c]
        num[r][c] = {"t": n, "br": f} if isinstance(n, str) else {**n, "br": f}

# The thumbs that, with the held one, turn FUN on
num[3][1] = {"h": "FUN"}
layers["NAV"][3][0] = {"h": "FUN"}

yaml.safe_dump(km, open(path, "w"), allow_unicode=True, sort_keys=False)
