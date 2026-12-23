# mcsum.sh KDIR : short view of a finished mc.sh batch
cd LANEROOT/p9_b7; k=$1
echo "== pc"; grep -v "RELOCATION_MATCH\|EXACT" pc_m_$k.out | tail -6 | cut -c1-200; echo "== neq NEW"; grep " NEW " $k/neq.txt | cut -c1-170; echo "neq $(wc -l < $k/neq.txt) reach=y $(grep -c 'reach=y' $k/neq.txt)"
for f in ucb spl nm vtpre nohome pm ho; do echo "== $f"; tail -3 $k/$f.out | cut -c1-220; done; echo "== closes"; tail -3 $k/closes.out | cut -c1-900; echo "== tests"; grep -vc PASS $k/tests.out; grep -v PASS $k/tests.out | head -5 | cut -c1-200; echo "== homes"; tail -3 $k/homes.log | cut -c1-200
