#!/usr/bin/env bash
# job519_3.sh: the final B1 text (pragmas after the includes): chain511, then the B1 definer link on the new objects.
: ${S:?}; W=$S/w22/agentNF522; cd $W
bash tools/chain511.sh B1 > work/chain_B1f.out 2>&1
D=$W/work/tc_defB1/wd; OB=""; for a in 0041c780 0041c7a0 0041c7c0 00440770 00443140 00646567 00655048 0099b510 00443f90; do OB="$OB $D/${a:0:2}/${a:2:2}/$a/$a.obj"; done
bash tools/deflink504.sh B1 'Draw@CDraw2DText|clear@|_List_iterator' $W/work/wd_B1n/00/65/006541d1/006541d1.obj $W/work/wd_B1h/00/65/006541d1/006541d1.obj $OB -- $W/work/wd_B1n/00/65/006541d1/006541d1.obj $OB > work/deflink_B1.out 2>&1
echo done > work/job519_3.done
