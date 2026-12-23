#!/bin/bash
# gatecopies.sh ROW ... : land_check step 5's reading (pk_all --nohome --reach-vtables) of the no-home copies of new and unedited objects; one line per copy: row, side, verdict, source, size, leafref, reach, symbol
R1=$(cd $(dirname $0)/.. && pwd); cd $S/wt_gen; export W=$S/wt_gen
for o in "$@"; do L=$(awk -F'\t' -v a=$o '$1""==a""{print $2}' $S/lanes/LK2/lp4/self.tsv | head -1)
  for s in new old; do f=$R1/work/cl/$o.obj; [ $s = old ] && f=$S/lanes/LK2/lp4/obj/$o.obj
    nice -n 10 python3 -I -B tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py $f $o "--leaf=$L" --tsv --nohome=rebuild/oracles/nohome_copies.tsv --reach-vtables 2>&1 | awk -F'\t' -v o=$o -v s=$s '($1=="NOADDR" || $1 ~ /^NOHOME_/ || $1 ~ /^NEQ/) && $5=="pickany"{print o"\t"s"\t"$1"\t"$4"\t"$6"\t"$8"\t"$9"\t"$NF}'; done; done
