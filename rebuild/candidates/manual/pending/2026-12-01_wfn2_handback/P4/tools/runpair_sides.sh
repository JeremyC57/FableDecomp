#!/usr/bin/env bash
# runpair481.sh <batch>: vland --recheck-landed of the HEAD payload (recheck.py over the batch rows) and of the new payload
# (batches/<b>/rows/<a>.cpp, batches/<b>/tests/<a>_test.cpp when present) under ONE LANDVERIFY_WORK path (work/wd_<b>), moved aside to
# wd_<b>h / wd_<b>n. Runs from work/rsroot (symlinked src/include/tests, COPIED catalog + oracles) with FABLE_ROOT=rsroot, so nothing
# it writes can reach the repo. NF443 runpair.sh with clean.py instead of rm (NF481). Launch with nohup; the vland lines carry timeout.
set -u
[ -e /tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS ] && { echo "LANDING_IN_PROGRESS: refused"; exit 3; }
: ${S:?}; W=$S/w22/wfn2/P4; b=$1; B=$W/batches/$b; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; export FABLE_ROOT=$W/work/rsroot
cd $W/work/rsroot
LT=tools/decomp_pipeline/linux_lane/lane_tools
mkdir -p $W/work/p_${b}h; python3 $LT/recheck.py $W/work/p_${b}h $(cat $B/rows.txt) > $W/work/p_${b}h.log 2>&1
python3 - "$B" "$W" "$b" <<'PY'
import json, sys, os, shutil, re
B, W, b = sys.argv[1:4]
p = json.load(open(f'{W}/work/p_{b}h/payload.json'))
for x in p['result']['authored']:
    f = f"{B}/rows/{x['address']}.cpp"
    if os.path.exists(f):
        x['source_cpp'] = open(f, encoding='utf-8').read()
        m = re.search(r'^// Leaf:\s*(\S+)', x['source_cpp'], re.M)
        if m: x['leaf'] = m.group(1)
    t = f"{B}/tests/{x['address']}_test.cpp"
    if os.path.exists(t): x['test_cpp'] = open(t, encoding='utf-8').read()
os.makedirs(f'{W}/work/p_{b}n', exist_ok=True)
json.dump(p, open(f'{W}/work/p_{b}n/payload.json', 'w'))
shutil.copy(f'{W}/work/p_{b}h/oracle.tsv', f'{W}/work/p_{b}n/oracle.tsv')
PY
for k in ${SIDES:-h n}; do
  python3 $CLEAN $W $W/work/wd_$b > /dev/null
  timeout 900 env LANDVERIFY_WORK=$W/work/wd_$b python3 -u $LT/vland.py $W/work/p_${b}${k}/payload.json $W/work/p_${b}${k}/oracle.tsv --recheck-landed > $W/work/vland_${b}${k}.log 2>&1
  python3 $CLEAN $W $W/work/wd_${b}${k} > /dev/null; mv $W/work/wd_$b $W/work/wd_${b}${k}
done
echo RUNPAIR_DONE > $W/work/runpair_${b}.done
