# fin0.sh KIT LANE: closing checks of a kit that changes no table line. The orphan step of preb.sh stops there because it finds the tables unchanged; that is the ONLY stop let through, and only if step 3 applied 0 lines
S=SCRATCH; L=$S/lanes/CD2; K=$1; cd $L
[ -s $2/fin.log ] && grep -q FINDONE $2/fin.log && { echo "closing checks ran already"; exit 0; }
grep -q " rows, 0 findings," $K.pk5.txt || { echo "$K STEP 5 HAS A FINDING"; cat $K.pk5.txt; exit 1; }
grep -q PRECHECK_PASS $K.pb.log && grep -q "^PREBDONE" $K.pb.log && ! grep -q CHAIN_STOP $K.pb.log || { echo "$K NOT CLEAN"; exit 1; }
[ "$(grep -c STOP $K.pb.log)" = 1 ] && grep -q "^STOP step 3d: the tables of the kit are not applied" $K.pb.log && grep -q "^table lines 0 to apply" $K.preb.txt && grep -q "^self_symbols lines added 0 replaced (in-place rows) 0" $K.preb.txt || { echo "$K ANOTHER STOP"; grep STOP $K.pb.log; exit 1; }
grep -q "^PREBDONE\|STOP" $2/build1.log; nice -n 10 bash $2/fin.sh > $2/fin.log 2>&1; tail -75 $2/fin.log | cut -c1-220; echo "FIN0DONE $K"
