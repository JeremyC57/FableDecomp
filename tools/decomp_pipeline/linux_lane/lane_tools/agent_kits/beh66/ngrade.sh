#!/bin/bash
# ngrade.sh <run>: new-row batch: payload.json + rows.tsv from spec.tsv (address class length leaf relocs) + rows/<a>.cpp + tests/<a>_test.cpp,
# oracle (oracle_from_exe -> $S/batch/BEH66_<run>_oracle.tsv), vland strict headers + strict leaf, overlay <run>/HEADERS or empty, cl watchdog 150 s -> logs/vland_strict.log
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; n=$(basename $R); mkdir -p $R/logs; SH=${SH:-1}
python3 - $R <<'PY'
import sys,json,re
R=sys.argv[1]; auth=[]; rows=['address\tmodule\tname\tlength']
for l in open(R+'/spec.tsv'):
    a,c,n,leaf=l.rstrip('\n').split('\t')[:4]
    src=open(f'{R}/rows/{a}.cpp').read(); tst=open(f'{R}/tests/{a}_test.cpp').read()
    m=re.search(r'^// Leaf: (\S+)',src,re.M); assert m and m.group(1)==leaf,(a,leaf); assert f'{a}_TEST PASS' in tst
    auth.append(dict(address=a,module=c,name='Alloc',source_cpp=src,test_cpp=tst,pass_pattern=f'{a}_TEST PASS',leaf=leaf)); rows.append(f'{a}\t{c}\tAlloc\t{n}')
json.dump({'result':{'authored':auth}},open(R+'/payload.json','w'),indent=1); open(R+'/rows.tsv','w').write('\n'.join(rows)+'\n')
open(R+'/rows.txt','w').write(''.join(l.split('\t')[0]+'\n' for l in rows[1:]))
PY
cd $W; python3 $T/chunk_pool/oracle_from_exe.py $R/rows.tsv BEH66_$n > /dev/null 2>&1
ov=$A/emptyovl; [ -d $R/HEADERS ] && ov=$R/HEADERS
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
rm -rf $A/lvw_$n
FABLE_ROOT=$W FABLE_HDR_OVERLAY=$ov LANDVERIFY_STRICT_HEADERS=$SH LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$A/lvw_$n \
  timeout 1800 python3 -u $T/vland.py $R/payload.json $S/batch/BEH66_${n}_oracle.tsv > $R/logs/vland_strict.log 2>&1 &
VP=$!
while kill -0 $VP 2>/dev/null; do
  for p in $(pgrep -f "lvw_$n/" 2>/dev/null); do et=$(ps -o etimes= -p $p | tr -d ' '); if ps -o args= -p $p | grep -q 'cl.exe' && [ -n "$et" ] && [ "$et" -gt 150 ]; then echo "WATCHDOG kill $p" >> $R/logs/watchdog.log; kill $p; fi; done
  sleep 5
done
wait $VP; grep -E '^[0-9a-f]{8} ' $R/logs/vland_strict.log | cut -c1-200
