# build1.sh: C_NMIX_24 at bbd2f385a9: tables to the base, inputs again, build line, ct2
S=SCRATCH; L=$S/lanes/CD2; cd $L/x24; B=$(git -C $S/wt_gen rev-parse bbd2f385a9); echo $B > commit.txt; BASEREF=$B bash $L/tools/htup.sh | tail -1; git -C $S/wt_gen show $B:rebuild/oracles/link_order.txt | cmp - $L/ht/rebuild/oracles/link_order.txt || exit 1
bash fill.sh | tail -3; echo $B > base.txt; bash $L/tools/thinof.sh $B $L/in/C_NMIX_24/rows.txt; python3 $L/tools/prune.py C_NMIX_24 $B
BASEREF=$B bash line.sh > line.log 2>&1; echo ENDED >> line.log; cut -c1-300 line.log
bash $L/d4/ct2.sh C_NMIX_24 $L/x24 > ct2.log 2>&1; cut -c1-300 ct2.log; echo BUILD1DONE
