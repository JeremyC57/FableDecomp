#!/bin/bash
# stage.sh KIT DIR [TREE]: ready files and headers of one kit -> DIR in tree layout; prints what is left for a hand. TREE = tree to merge with (kits landed since)
exec python3 "$(dirname "$(readlink -f "$0")")/stage.py" "$@"
