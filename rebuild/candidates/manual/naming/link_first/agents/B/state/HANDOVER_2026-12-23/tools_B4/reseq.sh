# reseq.sh KDIR KIT : after a stop at the pre-check with a repaired kit list: pre-check, 7b, orphans, gate (rest of seqN.sh, nothing skipped after post.sh step pre)
exec 9>LANEROOT/p9_b4/wtree.lock; flock 9
source LANEROOT/p9_b4.env; T=$S/p9_b4/tools; D=$S/p9_b4/$1; export B4_GONE=$D/GONE.tsv
bash $T/pre.sh $2 4 > $D/post2.log 2>&1; cat $D/post2.log >> $D/post.log; cp $D/post2.log $D/post.log
grep -q PRECHECK_PASS $D/post.log && { python3 $S/sr/precheck_7b.py $S/p9_b4/pf/$2/sdo $S/codex_review/kits/$2 > $D/pre7b.log 2>&1 || { tail -3 $D/pre7b.log >> $D/post.log; echo "POST_STOP 7b" >> $D/post.log; false; }; } && { bash $T/orph.sh $2 > $D/orph.log 2>&1; grep -q ORPH_PASS $D/orph.log || { tail -8 $D/orph.log >> $D/post.log; echo "POST_STOP 3d orphans" >> $D/post.log; false; }; } && { [ -f $S/p9_b4/GATE_WAIT ] && echo "GATE_HELD: $(cat $S/p9_b4/GATE_WAIT)" >> $D/post.log || bash $T/gate.sh $2 > $D/gate.out 2>&1; }; echo SEQN_DONE >> $D/post.log
