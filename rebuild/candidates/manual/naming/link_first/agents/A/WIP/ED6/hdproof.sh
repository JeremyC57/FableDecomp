#!/bin/bash
# hdproof.sh PART HEADER.. : the header proof for the rows that the builder's 3 include levels do not reach: list (hdrdeep.py), equiv_check.py old v new over them, control with a marker line in each header (hdrreach.py counts the rows that open one)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/keep/ED6/e.sh; P=$1; shift; H=$S/lanes/ED2/hd$P; W=$S/lanes/ED2/snap; mkdir -p $H; export W
cd $N; python3 -B $S/keep/ED6/hdrdeep.py $H $N/w/$P/rebuild/include > $H/deep.log 2>&1; tail -2 $H/deep.log
rm -rf "${H:?}/old" "${H:?}/new" "${H:?}/mark"; cp -r $W/rebuild/include $H/old; cp -r $W/rebuild/include $H/new
for h in "$@"; do cp $N/w/$P/rebuild/include/$h $H/new/$h; done; diff -rq $H/old $H/new; cp -r $H/new $H/mark; for h in "$@"; do printf 'int ED6_MARK_%s;\n' $(basename $h .h) >> $H/mark/$h; done
cd $W; EQ=tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py
nice -n 12 python3 -B $EQ $H/old $H/new $H/EQ_missed.tsv $H/missed.txt > $H/eq.log 2>&1; tail -1 $H/eq.log; echo "differ: $(wc -l < $H/EQ_missed.tsv)"
nice -n 12 python3 -B $EQ $H/old $H/mark $H/EQ_mark.tsv $H/missed.txt > $H/eqm.log 2>&1; echo "with the marker: $(cut -f1 $H/EQ_mark.tsv | sort -u | wc -l) rows, $(wc -l < $H/EQ_mark.tsv) lines"
for h in "$@"; do basename $h; done > /tmp/ed6_ch.txt; nice python3 -B $S/keep/ED6/hdrreach.py $H 2>&1 | tail -4 | cut -c1-300; echo "HDPROOF $P END"
