# build1.sh: C_NSOUND_2 at the lane's head (lanes/HEAD4, moved by main only): inputs again, build line, ct2
S=SCRATCH; L=$S/lanes/CD2; cd $L/n2; B=$(cat $S/lanes/HEAD4); [ "$(cat $L/tree/BASE)" = $B ] || { echo "STOP tree and HEAD4 differ"; exit 1; }; echo $B > commit.txt
git -C $S/wt_gen show $B:rebuild/oracles/link_order.txt | cmp - $L/ht/rebuild/oracles/link_order.txt || exit 1
bash fill.sh | tail -3; echo $B > base.txt; bash $L/tools/thinof.sh $B $L/in/C_NSOUND_2/rows.txt; python3 $L/tools/prune.py C_NSOUND_2 $B
BASEREF=$B bash line.sh > line.log 2>&1; echo ENDED >> line.log; cut -c1-300 line.log
bash $L/d4/ct2.sh C_NSOUND_2 $L/n2 > ct2.log 2>&1; cut -c1-300 ct2.log; echo BUILD1DONE
