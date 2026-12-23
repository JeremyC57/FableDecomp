cd LANEROOT/p9_b4
while ! grep -q UPD_END k_o9s/hg.log; do sleep 3; done
bash k_ha/upd.sh 00917050 009170b0 009652c0; cp k_ha/fin.log k_ha/fin3.log; bash k_ha/pre2.sh HEROABILITY; echo HA_END >> k_ha/upd3.out
bash k_lo/upd.sh 00440180 0059266b 00592d0a 00673c60 00673ca0 00673cf0 006b6560 00963640 006b6180 00599d5c 00442350 0059310d 006741e0 00674400 006b6b30 00b97cb0 00722130 009b71b0 009b05f0 009b7ca0 009b83b0 00ae2d90 00ae3c30 00c123b0 0065b6dd 0065f4e2 0065f50a 0065f532 0065f55a 0065f582 0065f5aa 0057ae53 0057f5e1 0057f525 0057fe01 005805c9; cp k_lo/fin.log k_lo/fin2.log; bash k_lo/pre2.sh LEFTOVER; echo LO2_END >> k_lo/upd2.out
bash k_o9s/upd.sh 007f9e70 0080ad90 0080bab0 0080bd30 007faa20 007fac80; cp k_o9s/fin.log k_o9s/fin4.log; bash k_o9s/pre2.sh TARGETSORT; echo ADD2_END >> k_o9s/add2.out
