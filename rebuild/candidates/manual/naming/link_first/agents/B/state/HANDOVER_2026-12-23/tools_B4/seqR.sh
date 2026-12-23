# seqR.sh KDIR KIT : as seqN.sh, but only from the pre-check on (the kit folder is ready and all earlier checks have passed)
exec 9>LANEROOT/p9_b4/wtree.lock; flock 9
source LANEROOT/p9_b4.env; T=$S/p9_b4/tools; D=$S/p9_b4/$1; export B4_GONE=$D/GONE.tsv; export FABLE_ROOT=$W
sed -i '/CHAIN_STOP\|SEQN_DONE\|PRECHECK_PASS/d' $D/post.log; bash $T/pre.sh $2 4 >> $D/post.log 2>&1
grep -q PRECHECK_PASS $D/post.log && { python3 $S/sr/precheck_7b.py $S/p9_b4/pf/$2/sdo $S/codex_review/kits/$2 > $D/pre7b.log 2>&1 || { tail -3 $D/pre7b.log >> $D/post.log; echo "POST_STOP 7b" >> $D/post.log; false; }; } && { bash $T/orph.sh $2 > $D/orph.log 2>&1; grep -q ORPH_PASS $D/orph.log || { tail -8 $D/orph.log >> $D/post.log; echo "POST_STOP 3d orphans" >> $D/post.log; false; }; } && bash $T/gate.sh $2 > $D/gate.out 2>&1; echo SEQN_DONE >> $D/post.log
