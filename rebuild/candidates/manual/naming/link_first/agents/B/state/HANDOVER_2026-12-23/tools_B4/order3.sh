cd LANEROOT/p9_b4
while ! grep -q LO2_END k_lo/upd2.out; do sleep 3; done
bash tools/syncxh.sh > syncxh.out 2>&1; python3 tools/syncx2.py > syncx2.out 2>&1; cp k_lo/ppn/*.h x2/rebuild/include/engine/
bash k_lo/upd.sh 00a0be10 00a0a550 00a0a610 00a7bf70 004fde80 005079c0 0084b010 008954a0 0061a8a0 0061a9d0 0061aa80 0061ab30 0061ac60 0061ad60 00563920 00567240 00567a40 006b6180 006b6560; cp k_lo/fin.log k_lo/fin5.log; bash k_lo/pre2.sh LEFTOVER; echo LO5_END >> k_lo/upd5.out
