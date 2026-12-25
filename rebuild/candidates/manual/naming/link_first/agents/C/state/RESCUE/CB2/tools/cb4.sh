# cb4.sh PREFIX.. : copies_before.py for my own kits (PREFIX_all.txt, _ren.txt)
. /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; export W=$S/wt_cb2_g FABLE_ROOT=$S/wt_cb2_g
for p in "$@"; do (echo -e "owner\told\tnew\ttarget"; tr = '\t' < $L/${p}_ren.txt | awk -F'\t' '{print $1"\t-\t"$2"\t"$1}') > $L/pc/$p.hand; echo "== $p"; nice -n 15 python3 $S/research/copies_before.py $L/pc/$p.hand $L/${p}_all.txt $L/pc/o_$p names 2>&1 | tail -20 | cut -c1-260; done
