# trial of all rows, tests, then the whole dry pass (own objects included)
S=${SCRATCH:?}; L=$S/lanes/CB2; K=C_ONE_14; R=$L/r/$K; renice -n 19 $$ >/dev/null
bash $L/tools/rehd.sh $K; exec 8> $S/swarm/chain.slot; flock 8; bash $L/r/trn.sh $K tfin $(cat $R/in.txt) >/dev/null 2>&1; echo "TRIAL $(grep -c ' EQUAL ' $R/tfin) of $(grep -c . $R/in.txt)"
(. $L/e.sh; export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"; KT_RAW=1 TT=wt_cb2_h bash $L/tools/ktest.sh $K); grep KIT_TESTS $R/ktest.out; exec 8>&-
bash $L/r/copychk.sh $K > /dev/null 2>&1   # cc/ of new rows, before ahead.sh reads it
(exec 7> $L/G.lock; flock 7; git -C $S/wt_cb2_g checkout -q --detach origin/FullDecomp-C; git -C $S/wt_cb2_g log -1 --format='gate tree %h')   # as one15m.sh
bash $L/tools/drypass.sh $K; echo N_DONE $(date +%T)
