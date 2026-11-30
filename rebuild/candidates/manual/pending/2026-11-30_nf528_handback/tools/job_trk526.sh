#!/usr/bin/env bash
# job_trk526.sh: unit dirs (mkunit, HEAD payloads), the combined spec (mkspec per batch, merged), then base and unit tracker dry runs on the
# same tree (trk_sandbox25 via hptools/job_trk.sh) and trkdiff. Sequential; no compile beside it.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset FABLE_HDR_OVERLAY TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; A=$S/w22/agentNF528; W=$A/work
python3 -I -B $A/hptools/mkunit.py $A/batches/A1 $W/pay $A/rows_p1 $(cat $A/batches/A1/rows.txt) > $W/mkunit_A1.log 2>&1
python3 -I -B $A/hptools/mkunit.py $A/batches/A3 $W/pay $A/rows_i3 $(cat $A/batches/A3/rows.txt) > $W/mkunit_A3.log 2>&1
python3 -I -B $A/hptools/mkspec.py $A/batches/A1 h1 g1 $W/spec_A1.json > $W/mkspec.log 2>&1
python3 -I -B $A/hptools/mkspec.py $A/batches/A3 h3 g3 $W/spec_A3.json >> $W/mkspec.log 2>&1
python3 -I -B - <<'PY'
import json
W='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF528/work'
a=json.load(open(W+'/spec_A1.json')); b=json.load(open(W+'/spec_A3.json'))
s=dict(units=a['units']+b['units'])
if b.get('catalog') or a.get('catalog'): s['catalog']=(a.get('catalog') or [])+(b.get('catalog') or [])
if a.get('table_add_file'): s['table_add_file']=a['table_add_file']
json.dump(s,open(W+'/spec_all.json','w'),indent=1); print('MERGED',len(s['units']))
PY
bash $A/hptools/job_trk.sh base1 -
bash $A/hptools/job_trk.sh u1 $W/spec_all.json
python3 -I -B $A/hptools/trkdiff.py $W/trk/base1/status/rec.json $W/trk/u1/status/rec.json $W/spec_all.json $A/evidence/tracker/trkdiff.tsv > $A/evidence/tracker/trkdiff.txt 2>&1
echo JOBDONE > $W/trk526.done
