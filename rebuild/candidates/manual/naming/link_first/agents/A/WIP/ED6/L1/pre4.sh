# pre4.sh : the pre-check line of nc/finish2.sh alone, for C_ONE_LEFT1; its result replaces the stop lines in fin_C_ONE_LEFT1.log's pre-check part
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED2.env; cd $W; K=C_ONE_LEFT1; KD=$KITS/$K; T=tools/decomp_pipeline/linux_lane/lane_tools; F=$L/fin_$K.log
bash $KEEP/restore.sh; [ -z "$(git status --porcelain -- rebuild tools)" ] || { echo "tree not clean"; exit 1; }
LAND_PRE=1 bash $S/gate_slot.sh nice -n 10 bash $T/coordinator/kit/land_check.sh $KD $L/out_$K > $KD/logs/precheck.log 2>&1; bash $KEEP/restore.sh
sed -i '/^== pre-check/,$d' $F; { echo "== pre-check (run again alone, after the five lines of RESIDUAL_OK.tsv)"; tail -2 $KD/logs/precheck.log | cut -c1-300; echo "FINISH $K END"; } >> $F; tail -4 $F
