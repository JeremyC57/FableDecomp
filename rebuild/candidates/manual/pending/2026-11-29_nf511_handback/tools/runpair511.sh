#!/usr/bin/env bash
# runpair511.sh (NF511: runpair510 with FABLE_HDR_OVERLAY=$OVL_INC exported for the NEW vland only (F510-2), never the HEAD one.
# runpair510.sh (NF510: runpair489 + the batch CATALOG_FIELDS.tsv CompilerFlags / Module applied to the NEW payload only, as recheck.py derives flags). runpair481.sh <batch>: vland --recheck-landed of the HEAD payload (recheck.py over the batch rows) and of the new payload
# (batches/<b>/rows/<a>.cpp, batches/<b>/tests/<a>_test.cpp when present) under ONE LANDVERIFY_WORK path (work/wd_<b>), moved aside to
# wd_<b>h / wd_<b>n. Runs from work/rsroot (symlinked src/include/tests, COPIED catalog + oracles) with FABLE_ROOT=rsroot, so nothing
# it writes can reach the repo. NF443 runpair.sh with clean.py instead of rm (NF481). Launch with nohup; the vland lines carry timeout.
set -u
: ${S:?}; W=$S/w22/agentNF511; b=$1; B=$W/batches/$b; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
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
cf = f'{B}/CATALOG_FIELDS.tsv'
BASE = ['/O2', '/Oy', '/W3']
if os.path.exists(cf):
    for l in open(cf).read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) < 5: continue
        for x in p['result']['authored']:
            if x['address'] != q[1]: continue
            if q[2] == 'Module': x['module'] = q[4]
            if q[2] == 'CompilerFlags':
                fl = q[4].split(); extra = [f for f in fl if f not in BASE]
                if any(re.match(r'/O[12sxtdgib]', f) for f in fl) and '/Oy' not in fl and '/Oy-' not in extra: extra.append('/Oy-')
                if extra: x['flags'] = extra
                else: x.pop('flags', None)
os.makedirs(f'{W}/work/p_{b}n', exist_ok=True)
json.dump(p, open(f'{W}/work/p_{b}n/payload.json', 'w'))
shutil.copy(f'{W}/work/p_{b}h/oracle.tsv', f'{W}/work/p_{b}n/oracle.tsv')
PY
for k in h n; do
  python3 $CLEAN $W $W/work/wd_$b > /dev/null
  OV=""; [ $k = n ] && [ -n "${OVL_INC:-}" ] && OV="FABLE_HDR_OVERLAY=$OVL_INC"
  timeout 900 env -u FABLE_HDR_OVERLAY $OV LANDVERIFY_WORK=$W/work/wd_$b python3 -u $LT/vland.py $W/work/p_${b}${k}/payload.json $W/work/p_${b}${k}/oracle.tsv --recheck-landed > $W/work/vland_${b}${k}.log 2>&1
  python3 $CLEAN $W $W/work/wd_${b}${k} > /dev/null; mv $W/work/wd_$b $W/work/wd_${b}${k}
done
echo RUNPAIR_DONE > $W/work/runpair_${b}.done
