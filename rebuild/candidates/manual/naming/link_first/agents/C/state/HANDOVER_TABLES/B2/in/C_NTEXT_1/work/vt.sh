S=SCRATCH; L=$S/lanes/CB3; K=C_NTEXT_1; rm -rf $L/nv/vtp/$K; export S
flock -s $S/lanes/head3.lock bash $S/swarm/trial.sh timeout 3000 bash $L/tools/vtpre.sh $K; python3 $L/hn/hand.py $K; echo VTDONE
