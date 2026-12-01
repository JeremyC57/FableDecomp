#!/usr/bin/env bash
# probe569.sh <tag> <addr> <draft.cpp> [overlay dir]: one-row probe. recheck.py payload of <addr> (HEAD catalog entry, HEAD test), its
# source replaced by <draft.cpp> (and its Leaf), graded with vland --recheck-landed into work/pr_<tag> from work/rsroot
# (FABLE_ROOT=rsroot); FABLE_HDR_OVERLAY=<overlay dir> when given (new side only, F510-2). Log work/pr_<tag>.log; object kept.
set -u
[ -e /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS ] && { echo "LANDING_IN_PROGRESS: refused"; exit 3; }
: ${S:?}; W=$S/w22/wfn2/P1; t=$1; a=$2; d=$3; ov=${4:-}
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; export FABLE_ROOT=$W/work/rsroot
cd $W/work/rsroot; LT=tools/decomp_pipeline/linux_lane/lane_tools
python3 /home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py $W $W/work/pr_$t $W/work/prp_$t > /dev/null
mkdir -p $W/work/prp_$t; python3 $LT/recheck.py $W/work/prp_$t $a > $W/work/prp_$t.rlog 2>&1
python3 - $W/work/prp_$t/payload.json $d "${PT:-}" <<'PY'
import json, sys, re
p, d, pt = sys.argv[1:4]; j = json.load(open(p)); src = open(d, encoding='utf-8').read()
for x in j['result']['authored']:
    x['source_cpp'] = src; m = re.search(r'^// Leaf:\s*(\S+)', src, re.M)
    if m: x['leaf'] = m.group(1)
    if pt: x['test_cpp'] = open(pt, encoding='utf-8').read()
json.dump(j, open(p, 'w'))
PY
if [ -n "$ov" ]; then export FABLE_HDR_OVERLAY=$ov; fi
timeout 900 env LANDVERIFY_WORK=$W/work/pr_$t python3 -u $LT/vland.py $W/work/prp_$t/payload.json $W/work/prp_$t/oracle.tsv --recheck-landed > $W/work/pr_$t.log 2>&1
echo "PROBE_DONE $t $(grep -E 'MATCH|DIFFER|FAIL|ERROR' $W/work/pr_$t.log | grep -v WARN | head -2 | tr '\n' ' ')"
