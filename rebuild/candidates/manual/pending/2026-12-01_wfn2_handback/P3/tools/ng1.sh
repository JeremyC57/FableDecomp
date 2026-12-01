#!/usr/bin/env bash
# ng1.sh <tag> <addr> <file> <leaf> [flags...]: one name_gate run (ng569.sh environment) -> work/ng_<tag>.txt
set -u
[ -e /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS ] && { echo "LANDING_IN_PROGRESS: refused"; exit 3; }
: ${S:?}; W=$S/w22/wfn2/P3; t=$1; a=$2; f=$3; L=$4; shift 4
source $S/wine/env.sh >/dev/null 2>&1; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; export FABLE_ROOT=$W/work/rsroot
export S=$W/work/fakeS LANDVERIFY_WORK=$W/work/lv; mkdir -p $S/wine/ng $LANDVERIFY_WORK
cd $W/work/rsroot; LT=tools/decomp_pipeline/linux_lane/lane_tools
timeout 900 python3 $LT/name_gate.py $a $f "$L" ${1:+--flags "$@"} > $W/work/ng_$t.txt 2>&1
grep -E "FAIL|DEBT|DESC|NAME_GATE" $W/work/ng_$t.txt
