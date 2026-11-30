#!/usr/bin/env bash
# job519_2.sh: B1 link-set compile (tc_defB1), the B1p pragma-placement scratch (runpair510 B1p), then the A1 and B1 definer links.
: ${S:?}; W=$S/w22/agentNF526; cd $W
bash tools/cen519.sh defB1 $W/work/def_B1_addrs.txt > work/defB1.out 2>&1
bash tools/runpair510.sh B1p > work/runpair_B1p.out 2>&1
C=$W/work/tc_cen2A1/wd
O="$C/00/44/004420d0/004420d0.obj $C/00/44/00443010/00443010.obj $C/00/44/00443cf0/00443cf0.obj $C/00/44/00444e90/00444e90.obj $C/00/9d/009d83e0/009d83e0.obj $C/00/44/00440c40/00440c40.obj $C/00/43/0043b570/0043b570.obj $C/00/4a/004a9b50/004a9b50.obj $C/00/44/00442610/00442610.obj $C/00/99/0099eae0/0099eae0.obj"
H=""; N=""; for a in 00443aa0 00444b40 00445350 00445400; do H="$H $W/work/wd_A1h/00/44/$a/$a.obj"; N="$N $W/work/wd_A1n/00/44/$a/$a.obj"; done
bash tools/deflink504.sh A1 'DeleteData|Reset|OnDie|Cleanup_00443cf0|Destroy_00445350' $W/work/plantA1/plant_a1.obj $H $O -- $N $O > work/deflink_A1.out 2>&1
D=$W/work/tc_defB1/wd; OB=""; for a in 0041c780 0041c7a0 0041c7c0 00440770 00443140 00646567 00655048 0099b510 00443f90; do OB="$OB $D/${a:0:2}/${a:2:2}/$a/$a.obj"; done
bash tools/deflink504.sh B1 'Draw@CDraw2DText|clear@|_List_iterator' $W/work/wd_B1n/00/65/006541d1/006541d1.obj $W/work/wd_B1h/00/65/006541d1/006541d1.obj $OB -- $W/work/wd_B1n/00/65/006541d1/006541d1.obj $OB > work/deflink_B1.out 2>&1
echo done > work/job519_2.done
