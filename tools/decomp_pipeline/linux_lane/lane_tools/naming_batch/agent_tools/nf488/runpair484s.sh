#!/usr/bin/env bash
# runpair484s.sh <tag> (NF484: runpair480.sh with LANDVERIFY_STRICT_HEADERS=1 on both vland launches, the r449d strict check; use its own tag, e.g. <batch>s)
# runpair480.sh <tag> <addr...>: NF483 copy of NF438 runpair.sh. vland --recheck-landed HEAD payload (recheck.py) and new payload
# (batches/$BATCH/rows/<a>.cpp, tests/<a>_test.cpp) under ONE LANDVERIFY_WORK path (work/wd_<tag>), moved aside to wd_<tag>h / wd_<tag>n.
# Changes from runpair.sh: no rm (clean.py only), `timeout 900` on each vland launch line, PYTHONDONTWRITEBYTECODE, runs from work/rsroot
# (a folder of symlinks to the repo's top-level entries, so relative paths resolve; nothing writes through them: --recheck-landed only).
set -u
export PYTHONDONTWRITEBYTECODE=1
W=$S/w22/agentNF488; B=$W/batches/${BATCH:?}; tag=$1; shift
CL=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
cd $W/work/rsroot
LT=tools/decomp_pipeline/linux_lane/lane_tools
mkdir -p $W/work/p_${tag}h; python3 $LT/recheck.py $W/work/p_${tag}h "$@" > $W/work/p_${tag}h.log 2>&1
python3 - "$B" "$W" "$tag" <<'PY'
import json, sys, os, shutil, re
B, W, tag = sys.argv[1:4]
p = json.load(open(f'{W}/work/p_{tag}h/payload.json'))
for x in p['result']['authored']:
    f = f"{B}/rows/{x['address']}.cpp"
    if os.path.exists(f):
        x['source_cpp'] = open(f, encoding='utf-8').read()
        m = re.search(r'^// Leaf:\s*(\S+)', x['source_cpp'], re.M)
        if m: x['leaf'] = m.group(1)
    t = f"{B}/tests/{x['address']}_test.cpp"
    if os.path.exists(t): x['test_cpp'] = open(t, encoding='utf-8').read()
os.makedirs(f'{W}/work/p_{tag}n', exist_ok=True)
json.dump(p, open(f'{W}/work/p_{tag}n/payload.json', 'w'))
shutil.copy(f'{W}/work/p_{tag}h/oracle.tsv', f'{W}/work/p_{tag}n/oracle.tsv')
PY
for k in h n; do  # NF484 strict: LANDVERIFY_STRICT_HEADERS=1 (r449d)
  python3 $CL $W $W/work/wd_$tag > /dev/null
  timeout 900 env LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_WORK=$W/work/wd_$tag python3 -u $LT/vland.py $W/work/p_${tag}${k}/payload.json $W/work/p_${tag}${k}/oracle.tsv --recheck-landed > $W/work/vland_${tag}${k}.log 2>&1
  python3 $CL $W $W/work/wd_${tag}${k} > /dev/null; mv $W/work/wd_$tag $W/work/wd_${tag}${k}
done
echo RUNPAIR_DONE > $W/work/runpair_${tag}.done
