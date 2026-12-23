cd LANEROOT/p9_b4
while ! grep -q LO2_END k_lo/upd2.out; do sleep 3; done
bash k_lo/upd.sh 00a0be10 00a0a550 00a0a610 00a7bf70 004fde80 005079c0 0084b010 008954a0; cp k_lo/fin.log k_lo/fin5.log; bash k_lo/pre2.sh LEFTOVER; echo LO5_END >> k_lo/upd5.out
