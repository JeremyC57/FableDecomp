#!/bin/bash
# st.sh ADDR... : tracker status, self spelling, binders of each address, lane/inflight hits
source /opt/fable_lane/p9_b7.env; cd $S/p9_b7
for a in "$@"; do grep -P "^$a\t" ns0/NAMES.tsv | cut -f1,2,4 | cut -c1-260; echo "   self: $(grep -P "^$a\t" bind.tsv.self | cut -f2 | cut -c1-230)"; awk -F'\t' -v a=$a '$2==a{print "   bind: " substr($1,1,200) " <- " $3}' bind.tsv; grep -l $a $S/p7_inflight/LANE_B[456].txt $S/p7_inflight/A_INFLIGHT.txt $S/p7_inflight/B[456].txt 2>/dev/null; done
