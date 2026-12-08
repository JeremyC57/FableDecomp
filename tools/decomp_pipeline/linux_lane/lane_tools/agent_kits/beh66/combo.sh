#!/bin/bash
# combo.sh <name> <run>...: a combined sim run dir $A/work/sim_<name> (rows, tests, NEWFILES, SELF_SYMBOLS, TABLE_CHANGES, HEADERS, new_payload) of
# the listed runs (landing order), then trksim2 (EXPECTED_MOVES) and witsim (post witness stage) over it; logs copied to each run's logs/sim_<name>/
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
N=$1; shift; U=$A/work/sim_$N; rm -rf $U; mkdir -p $U/rows $U/tests $U/logs; : > $U/rows.txt
echo -e "address\tsymbol\tstatus\tleaf_given" > $U/SELF_SYMBOLS.tsv; echo -e "action\tsymbol\ttarget\twitness\tnote" > $U/TABLE_CHANGES.tsv; echo -e "address\tpath" > $U/NEWFILES.tsv
python3 - "$U" "$@" <<'PY'
import sys,json,os
U=sys.argv[1]; ents=[]
for R in sys.argv[2:]:
    for f in ('new_payload.json','payload.json'):
        if os.path.exists(R+'/'+f): ents+=json.load(open(R+'/'+f))['result']['authored']; break
json.dump({'result':{'authored':ents}},open(U+'/new_payload.json','w'))
PY
for R in "$@"; do cat $R/rows.txt >> $U/rows.txt; cp $R/rows/*.cpp $U/rows/; [ -d $R/tests ] && cp $R/tests/*.cpp $U/tests/ 2>/dev/null
  tail -n +2 $R/SELF_SYMBOLS.tsv >> $U/SELF_SYMBOLS.tsv; tail -n +2 $R/TABLE_CHANGES.tsv >> $U/TABLE_CHANGES.tsv
  [ -f $R/NEWFILES.tsv ] && tail -n +2 $R/NEWFILES.tsv >> $U/NEWFILES.tsv; [ -d $R/HEADERS ] && { mkdir -p $U/HEADERS; cp -r $R/HEADERS/* $U/HEADERS/; }
  [ -f $R/relabel.tsv ] && cat $R/relabel.tsv >> $U/relabel.tsv; done
[ $(wc -l < $U/NEWFILES.tsv) -le 1 ] && rm $U/NEWFILES.tsv
if [ -f $U/NEWFILES.tsv ]; then export CATADD=$A/work/catadd_$N.tsv; : > $CATADD; for x in $(tail -n +2 $U/NEWFILES.tsv | cut -f1 | grep -v _test); do grep -h -P "^$x\t" $S/batch/BEH66_*_oracle.tsv | head -1 >> $CATADD; done; fi
bash $A/tools/trksim2.sh $U > /dev/null 2>&1; echo "moves:"; tail -n +2 $U/EXPECTED_MOVES.tsv
bash $A/tools/witsim.sh $U 2>&1 | tail -4
for R in "$@"; do mkdir -p $R/logs/sim_$N; cp $U/logs/witsim_* $U/EXPECTED_MOVES.tsv $R/logs/sim_$N/ 2>/dev/null; done
