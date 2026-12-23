# seqN.sh KDIR KIT [w2] : post + gate
exec 9>${B4_LOCK:-LANEROOT/p9_b4/wtree.lock}; flock 9   # one chain at a time on the shared worktree
source LANEROOT/p9_b4.env; T=$S/p9_b4/tools; D=$S/p9_b4/$1; export B4_GONE=$D/GONE.tsv
bash $T/post_cont.sh $D $2 $D/homes.txt >> $D/post.log 2>&1
grep -q PRECHECK_PASS $D/post.log && { python3 $S/sr/precheck_7b.py $S/p9_b4/pf/$2/sdo $S/codex_review/kits/$2 > $D/pre7b.log 2>&1 || { tail -3 $D/pre7b.log >> $D/post.log; echo "POST_STOP 7b" >> $D/post.log; false; }; } && { bash $T/orph.sh $2 > $D/orph.log 2>&1; grep -q ORPH_PASS $D/orph.log || { tail -8 $D/orph.log >> $D/post.log; echo "POST_STOP 3d orphans" >> $D/post.log; false; }; } && { [ -f $S/p9_b4/GATE_WAIT ] && echo "GATE_HELD: $(cat $S/p9_b4/GATE_WAIT)" >> $D/post.log || bash $T/gate.sh $2 > $D/gate.out 2>&1; }; echo SEQN_DONE >> $D/post.log
