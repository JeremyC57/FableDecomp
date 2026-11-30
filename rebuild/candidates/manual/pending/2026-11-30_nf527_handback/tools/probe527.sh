#!/usr/bin/env bash
# probe527.sh <addr> <new src> [flags...]: NF527 probe (probe524 + HEAD side). One VC7.1 compile of the row's HEAD source (repo) and one of
# the new source (cc.py; flags default /O2 /Oy /W3 = the catalog default), then DEF / UND of both (llvm-nm) and their differences, and
# pk_all --leaf=<the new source's // Leaf:> on the new object (the `# leaf` line plus every NEQ line). No bytes printed.
: ${S:?}; W=$S/w22/agentNF527; a=$1; src=$2; shift 2; mkdir -p $W/work/probe; o=$W/work/probe/$a.obj; oh=$W/work/probe/${a}_h.obj
source $S/wine/env.sh >/dev/null 2>&1; export PYTHONDONTWRITEBYTECODE=1
hs=$(awk -F'\t' -v a=$a '$1==a{print $14}' $W/work/cands.tsv); [ -n "$hs" ] || hs=$(python3 -c "import json;print(json.load(open('$W/work/trk_base0/rec.json'))['$a']['source'])")
[ -f $oh ] || timeout 900 python3 $W/tools/cc.py /home/user/FableDecomp/rebuild/src/compiled/$hs $oh "$@" | grep -v "^$" | grep -iv "^RC 0$" | head -5
timeout 900 python3 $W/tools/cc.py $src $o "$@" | grep -v "^$" | grep -iv "^RC 0$" | grep -v "^[a-z0-9_]*\.cpp$" | head -15
leaf=$(grep -m1 -oP '^//\s*Leaf:\s*\K\S+' $src)
d() { llvm-nm $1 2>/dev/null | awk '$2 ~ /^[TDBR]$/ {print $3}' | sort -u; }
u() { llvm-nm $1 2>/dev/null | awk '$1=="U" {print $2}' | sort -u; }
echo "DEF-: $(comm -23 <(d $oh) <(d $o) | tr '\n' ' ')"
echo "DEF+: $(comm -13 <(d $oh) <(d $o) | tr '\n' ' ')"
echo "UND-: $(comm -23 <(u $oh) <(u $o) | tr '\n' ' ')"
echo "UND+: $(comm -13 <(u $oh) <(u $o) | tr '\n' ' ')"
timeout 900 python3 -I -B $W/hp18tools/pk_all.py $o $a --leaf=$leaf --tsv 2>&1 | awk -F'\t' '/^# leaf/ || $1 ~ /^NEQ/ || /rror/' | cut -c1-300 | head -12
