# all4.sh KIT: every check on the inputs of a kit, one after another: vtpre, uckpre, tests, slots, leaf, chk.sh (census), slot0, census.py. -> d1/all_KIT.out
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/ht.sh; K=$1
echo "== vtpre"; bash $L/tools/vtpre.sh $K | grep -v ' OK$'; grep -c 'GATE2 OK' $L/nv/vtp/$K/n/*.vt | grep -c ':1'
echo "== uckpre"; bash $L/tools/uckpre.sh $K
echo "== tests"; bash $L/d1/pt2.sh $K > $L/d1/pt_$K.log 2>&1; tail -1 $L/d1/pt_$K.log; grep -c 'own object needed' $L/d1/pt_$K.log
echo "== local models"; python3 $LT/coordinator/kit/local_models.py $L/ktroot/codex_review/kits/$K HEAD | tail -2
echo "== slots"; python3 $L/d1/slots.py $L/nv/vtp/$K/n | tail -3
echo "== leaf"; python3 $L/d1/leaf.py | tail -4
bash $L/d1/chk.sh $K
echo "== slot0"; cat $L/nv/vtp/$K/n/*.vt > $L/d1/chk/$K.vtlog; python3 $S/lanes/CB1/t/slot0.py $L/d1/chk/$K.vtlog $L/in/$K/HAND.tsv
echo "== census"; python3 $L/d1/census.py $K | grep -v '^TABLE' | cut -c1-260; echo ALL4DONE
