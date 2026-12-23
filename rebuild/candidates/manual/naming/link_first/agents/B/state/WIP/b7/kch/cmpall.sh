source /opt/fable_lane/p9_b7/env2; B=/opt/fable_lane/p9_b7; cd $B; a=$1; [ -s kch/now/$a.obj ] || HW=$B/hw/ bash k30x/one.sh $a $B/kch/now >/dev/null 2>&1
r=$(python3 $W/$LT/coordinator/kit/comdat_cmp.py '??MCCharString@@QBE_NABV0@@Z' kch/no/0042a990.obj kch/now/$a.obj --norm-anon 2>&1); echo "$a $(echo "$r" | tail -1 | cut -c1-40) | $(echo "$r" | grep -i '^size' | tr -s ' \t' ' ')"
