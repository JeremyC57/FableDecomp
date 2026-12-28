# build1.sh: C_SHARED_3 at 46ea2dce9f: tables to the base, inputs again, build line, ct2
S=$S; L=$S/lanes/CD2; cd $L/s3; B=$(git -C $S/wt_gen rev-parse 21fc1e10c2); echo $B > commit.txt; BASEREF=$B bash $L/tools/htup.sh | tail -1; git -C $S/wt_gen show $B:rebuild/oracles/link_order.txt | cmp - $L/ht/rebuild/oracles/link_order.txt || exit 1
bash fill.sh | tail -3; echo $B > base.txt; bash $L/tools/thinof.sh $B $L/in/C_SHARED_3/rows.txt; python3 $L/tools/prune.py C_SHARED_3 $B
BASEREF=$B bash line.sh > line.log 2>&1; echo ENDED >> line.log; cut -c1-300 line.log
bash $L/tools/ct2.sh C_SHARED_3 $L/s3 > ct2.log 2>&1; cut -c1-300 ct2.log; echo BUILD1DONE
