#!/bin/bash
# sigcheck.sh KIT [HAND]: pdb_sig_check.py (A) on HAND.tsv plus the kit's own names (SELF_SYMBOLS.tsv), run from tree $W
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=$1; H=${2:-$L/k/$N/HAND.tsv}; cd ${CHKTREE:-$W}
mkdir -p $L/v12; cp $H $L/v12/sig_$N.tsv; [ -f $KITS/$N/SELF_SYMBOLS.tsv ] && awk -F'\t' '{print $1"\t"$2"\t"$2"\t"$1}' $KITS/$N/SELF_SYMBOLS.tsv >> $L/v12/sig_$N.tsv
git show ${BASEREF:-origin/FullDecomp-C}:tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/pdb_sig_check.py > $L/v12/psc.py; nice -n 10 python3 $L/v12/psc.py $L/v12/sig_$N.tsv
