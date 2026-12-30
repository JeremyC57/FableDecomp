S=SCRATCH; L=$S/lanes/CD2; K=C_NENGINE_1; [ "$(cat $S/swarm/tickets/lane4/KIT)" = $K ] || { echo STOP ticket; exit 1; }
S=$S python3 $S/swarm/ppclean.py | head -1; mkdir -p $L/nopreb; touch $L/nopreb/$K; export BASEREF=$(cat $S/lanes/HEAD4); bash $L/ne1/line.sh > $L/ne1/line.out 2>&1; tail -12 $L/ne1/line.out
cp $L/readme_nengine1.md $S/codex_review/kits/$K/README.md
grep -q "^LINEDONE" $L/ne1/line.out && ! grep -q "^STOP" $L/ne1/line.out && bash $S/swarm/builderrun.sh $K CD2; echo NE1BUILDEND
