source /opt/fable_lane/p9_b7/env2; B=/opt/fable_lane/p9_b7; cd $B; bash tools2/mkhh.sh $B/kfc
for a in $(cat kfc/A.txt); do bash tools2/try_hw.sh $B/kfc $a $B/kfc/p/$a.cpp > kfc/g_$a.txt 2>&1; grep "^==" kfc/g_$a.txt; cp kfc/g/$a/$a.obj kfc/no/; done
