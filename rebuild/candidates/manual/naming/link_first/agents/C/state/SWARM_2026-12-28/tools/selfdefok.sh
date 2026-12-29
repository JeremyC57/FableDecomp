# selfdefok.sh KIT DIR : the "**" lines of selfdef.py and its sum line in DIR/prekit.txt against DIR/selfdef.ok: exactly the same lines, or exit 1.
# The list is per kit and only after main has read the objects (main, 2026-12-29: C_NTEXT_10, functions that are static in the kit's object and in every other one).
K=$1; R=$2; [ -s $R/selfdef.ok ] || exit 1
seen=$(grep -E "^$K [0-9a-f]{8} \*\*|^$K new selves |CENSUS" $R/prekit.txt | sort); want=$(sort $R/selfdef.ok)
[ -n "$seen" ] && [ "$seen" = "$want" ] && { echo "$want" | sed 's/^/SELFDEF accepted by list: /'; exit 0; }
echo "SELFDEF the list does not fit"; exit 1
