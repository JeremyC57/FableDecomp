#!/usr/bin/env bash
# linkc2.sh: C2 definer link runs A (HEAD v new, with the six target rows' HEAD objects) and B (strong plant), serially.
source /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentNF568/tools/guard568.sh
: ${S:?}; W=$S/w22/agentNF568; source $S/wine/env.sh >/dev/null 2>&1; cd $W || exit 4; export S PYTHONDONTWRITEBYTECODE=1; unset TMPDIR TMP
H=$(ls $W/work/wd_C2h/*/*/00659ea9/00659ea9.obj); N=$(ls $W/work/wd_C2n/*/*/00659ea9/00659ea9.obj); T=$(ls $W/work/hobj_C2t/*.obj)
mkdir -p $W/work/plant; cp $N $W/work/plant/00659ea9_plant.obj
WATCH='RemoveThingFromTaskList|RemoveThingFromAllTasks'
timeout 900 python3 tools/link377.py C2A "$WATCH" $H $T -- $N $T > work/link_C2A.err 2>&1
timeout 900 python3 tools/link377.py C2B "$WATCH" $N $T -- $N $T $W/work/plant/00659ea9_plant.obj > work/link_C2B.err 2>&1
cp evidence/link_C2A.txt evidence/link_C2B.txt batches/C2/evidence/link/
grep -h "^## \|^duplicates\|^NEW_UNRESOLVED\|^UNRESOLVED\|^DEFINED\|RESOLVED_TO_GONE\|NOW_RESOLVED\|GONE_UNRESOLVED" batches/C2/evidence/link/link_C2A.txt batches/C2/evidence/link/link_C2B.txt | cut -c1-200
echo LINK_DONE
