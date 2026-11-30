#!/usr/bin/env bash
# link_hp24_i2b.sh (HP24 item 2): the definer link again with 0x009D83E0 added (its Leaf ??_G?$pair@VC3DVector@@VCCharString@@@std@@QAEPAXI@Z
# is a symbol the unit objects gain as pick-any; it has no self_symbols line). HEAD census object of 0x009D83E0 compiled first (root_head).
# Stated before the run (R504-8): if 0x009D83E0 defines that ??_G as a COMDAT, new duplicates = HEAD's (3), added 0; if it defines it
# non-COMDAT (strong), +1 ??_G?$pair... (unit pick-any copy v 0x009D83E0), which would be a hold. Control as before: exactly +1 ??1CDrawMiniMap.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP24
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
C=$A/work/cen_l2
FABLE_ROOT=$A/work/root_head python3 -I -B $A/tools/census_cc.py $C $A/work/link2b_add.txt > $A/work/cen_l2b.out 2>&1
cat $A/work/link2_set.txt $A/work/link2b_add.txt | sort -u > $A/work/link2b_set.txt
O=$A/work/obj_i2; L=$A/work/link2b; mkdir -p $L; S2=""; for a in $(cat $A/work/link2b_set.txt); do S2="$S2 $C/$a.obj"; done
timeout 900 python3 -I -B $A/tools/link_dups.py $L unit $S2 $O/head_00443cf0.obj $O/head_00444e90.obj -- $S2 $O/new2_00443cf0.obj $O/new2_00444e90.obj > $L/unit.txt 2>&1
timeout 900 python3 -I -B $A/tools/link_dups.py $L control $S2 $O/new2_00443cf0.obj $O/new2_00444e90.obj -- $S2 $O/new2_00443cf0.obj $O/new2_00444e90.obj $A/work/plant/mm_plant.obj > $L/control.txt 2>&1
timeout 900 python3 -I -B $A/tools/pk_all.py $O/new2_00443cf0.obj 00443cf0 --leaf='??1CDrawMiniMap@NPlayerGui@@QAE@XZ' --tsv --addrs=$A/work/addrs_i2.tsv > $A/evidence/i2/pk/pk_new2_00443cf0_a2.tsv 2>&1
timeout 900 python3 -I -B $A/tools/pk_all.py $O/new2_00444e90.obj 00444e90 --leaf='??_GCDrawMiniMap@NPlayerGui@@QAEPAXI@Z' --tsv --addrs=$A/work/addrs_i2.tsv > $A/evidence/i2/pk/pk_new2_00444e90_a2.tsv 2>&1
echo JOBDONE > $A/work/link2b.done
