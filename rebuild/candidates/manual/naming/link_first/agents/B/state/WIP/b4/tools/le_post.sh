# le_post.sh : B_LOGICERROR_1 (built by k_le/fin.py, not kitfin): step 5 + 6b alone, slot check, pre-check, gate. Runs after the chain, in $W
source /opt/fable_lane/p9_b4.env; T=$S/p9_b4/tools; K=B_LOGICERROR_1; KD=$S/codex_review/kits/$K; P=$S/p9_b4/pf
while ! grep -q CHAIN_DONE $S/p9_b4/chain.log; do sleep 20; done
git -C $W reset -q --hard; git -C $W clean -fdq -- rebuild ghidra_out docs tools naming; git -C $W fetch -q origin FullDecomp && git -C $W checkout -q --detach FETCH_HEAD || exit 3; echo "base $(git -C $W rev-parse --short=10 HEAD)"
python3 $T/fresh.py $KD | tail -2; mkdir -p $P/$K/o; cp $S/p9_b4/k_le/lq/*.obj $P/$K/o/
bash $T/sd.sh $K 14 $S/p9_b4/k_le > $P/sd_$K.log 2>&1; cat $P/sd_$K.log; python3 $T/stops.py $K $P/sd_$K.log || { echo POST_STOP step5; exit 1; }; grep -q '^rc=0' $P/sd_$K.log || { echo POST_STOP 6b; exit 1; }
cd $W; python3 $LT/link_first/coordinator/slot_name_check.py $KD 2>&1 | tail -4
bash $T/pre.sh $K 4 > $P/pre_$K.log 2>&1; cat $P/pre_$K.log; grep -q PRECHECK_PASS $P/pre_$K.log || { echo POST_STOP precheck; exit 1; }
bash $T/gate.sh $K > $S/p9_b4/k_le/gate.out 2>&1; echo LE_DONE
