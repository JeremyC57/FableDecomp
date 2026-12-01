#!/usr/bin/env bash
# linkc2.sh: C3 definer link runs A (HEAD v new, with the six target rows' HEAD objects) and B (strong plant), serially.
source /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentNF568/tools/guard568.sh
: ${S:?}; W=$S/w22/agentNF568; source $S/wine/env.sh >/dev/null 2>&1; cd $W || exit 4; export S PYTHONDONTWRITEBYTECODE=1; unset TMPDIR TMP
H=$(ls $W/work/wd_C3h/*/*/*/00b6*.obj | grep -v '\.t\.obj'); N=$(ls $W/work/wd_C3n/*/*/*/00b6*.obj | grep -v '\.t\.obj'); T=$(ls $W/work/hobj_C3t/*.obj)
mkdir -p $W/work/plant; cp $(ls $W/work/wd_C3n/*/*/00b66190/00b66190.obj) $W/work/plant/00b66190_plant.obj
WATCH='CEngineSkyRenderer'
timeout 900 python3 tools/link377.py C3A "$WATCH" $H $T -- $N $T > work/link_C3A.err 2>&1
timeout 900 python3 tools/link377.py C3B "$WATCH" $N $T -- $N $T $W/work/plant/00b66190_plant.obj > work/link_C3B.err 2>&1
cp evidence/link_C3A.txt evidence/link_C3B.txt batches/C3/evidence/link/
grep -h "^## \|^duplicates\|^NEW_UNRESOLVED\|^UNRESOLVED\|^DEFINED\|RESOLVED_TO_GONE\|NOW_RESOLVED\|GONE_UNRESOLVED" batches/C3/evidence/link/link_C3A.txt batches/C3/evidence/link/link_C3B.txt | cut -c1-200
echo LINK_DONE
