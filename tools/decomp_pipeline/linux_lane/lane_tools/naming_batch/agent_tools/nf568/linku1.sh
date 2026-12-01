#!/usr/bin/env bash
# linku1.sh: U1 definer link runs A (HEAD v new) and B (planted control), serially.
source /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentNF568/tools/guard568.sh
: ${S:?}; W=$S/w22/agentNF568; source $S/wine/env.sh >/dev/null 2>&1; cd $W || exit 4; export S PYTHONDONTWRITEBYTECODE=1; unset TMPDIR TMP
H=$(for a in $(cat batches/U1/rows.txt); do ls $W/work/wd_U1h/*/*/$a/$a.obj; done); N=$(for a in $(cat batches/U1/rows.txt); do ls $W/work/wd_U1n/*/*/$a/$a.obj; done); C=$(ls $W/work/cen/*.obj)
mkdir -p work/plant; cp work/wd_U1n/*/*/008424f0/008424f0.obj $W/work/plant/008424f0_plant.obj
WATCH='CCreatureAction_PlayAnimation@@QAE@'
timeout 900 python3 tools/link377.py U1A "$WATCH" $C $H -- $C $N > work/link_U1A.err 2>&1
timeout 900 python3 tools/link377.py U1B "$WATCH" $C $N -- $C $N $W/work/plant/008424f0_plant.obj > work/link_U1B.err 2>&1
cp evidence/link_U1A.txt evidence/link_U1B.txt batches/U1/evidence/link/
grep -h "^## \|^duplicates\|^NEW_UNRESOLVED\|^UNRESOLVED\|^DEFINED\|RESOLVED_TO_GONE\|NOW_RESOLVED\|GONE_UNRESOLVED" batches/U1/evidence/link/link_U1A.txt batches/U1/evidence/link/link_U1B.txt | cut -c1-200
echo LINK_DONE
