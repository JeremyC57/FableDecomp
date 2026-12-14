#!/bin/bash
# pk2.sh <root> <objdir> <outdir> addr... : pk_all --leaf=<Leaf line, else the self_symbols symbol of the repo> --tsv per row (rows may be in any 00/xx bucket)
R=$1; O=$2; D=$3; shift 3; mkdir -p $D; cd $R
for a in "$@"; do f=$(ls rebuild/src/compiled/00/${a:2:2}/*_$a.cpp | head -1); leaf=$(grep -m1 -oP '^//\s*Leaf:\s*\K\?\S+' $f); [ -z "$leaf" ] && leaf=$(awk -F'\t' -v a=$a '$1""==a""{s=$2} END{print s}' /home/user/FableDecomp/rebuild/oracles/self_symbols.tsv)
[ -f $O/00/${a:2:2}/$a/$a.obj ] && FABLE_ROOT=$R python3 -I -B /home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py $O/00/${a:2:2}/$a/$a.obj $a "--leaf=$leaf" --tsv > $D/$a.tsv 2>&1; done
