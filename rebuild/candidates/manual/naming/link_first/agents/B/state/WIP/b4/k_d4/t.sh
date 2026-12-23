#!/bin/bash
# t.sh SRC ADDR [flags]: try + leaf name + NEQ copies / compile errors
source /opt/fable_lane/p9_b4.env; X=$S/p9_b4/tools; s=$1; a=$2; shift 2
r=$(bash $S/p9_b4/k_d4/try.sh $s $a "$@"); o=$(tail -1 <<<"$r" | sed 's/obj: //'); d=$(dirname $o)
echo "$a $(head -1 <<<"$r" | cut -c1-90) $(grep -m1 '# pk_all leaf' $d/out | cut -c15-150)"
[ -f $o ] || bash $S/p9_b4/k_d4/cc.sh $s | head -${E:-6}
grep '^  *NEQ' $d/out | awk '{print "   NEQ",$3,$6,$7,$8,substr($9,1,130)}'
