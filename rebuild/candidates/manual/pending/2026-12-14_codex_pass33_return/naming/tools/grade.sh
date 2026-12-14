#!/bin/bash
# grade.sh <groupdir> : new strict + HEAD plain grades, objcmp, pairs
source $S/wine/env.sh >/dev/null 2>&1; cd /home/user/FableDecomp; L=tools/decomp_pipeline/linux_lane/lane_tools; T=$S/naming/tools; G=$1
rm -rf $G/wnew $G/whead
LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$G/wnew timeout 7200 python3 $L/vland.py $G/new/payload.json $G/new/oracle.tsv --recheck-landed > $G/new/grade.log 2>&1 </dev/null
# rows the strict header policy refuses: is HEAD's own text refused too? then grade them strict leaf + plain headers (HDR_AS_HEAD)
hp=$(grep -E '^[0-9a-f]{8} +HEADER_POLICY' $G/new/grade.log | awk '{print $1}')
: > $G/HDR_AS_HEAD.txt
if [ -n "$hp" ]; then
  python3 - $G $hp <<'PY'
import sys,json
G=sys.argv[1]; w=set(sys.argv[2:])
for k in ('head','new'):
    p=json.load(open(f'{G}/{k}/payload.json')); p['result']['authored']=[e for e in p['result']['authored'] if e['address'] in w]; json.dump(p,open(f'{G}/{k}/payload_hp.json','w'))
PY
  LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$G/wheadstrict timeout 7200 python3 $L/vland.py $G/head/payload_hp.json $G/head/oracle.tsv --recheck-landed > $G/head/grade_strict.log 2>&1 </dev/null
  LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$G/wnew timeout 7200 python3 $L/vland.py $G/new/payload_hp.json $G/new/oracle.tsv --recheck-landed > $G/new/grade_hp.log 2>&1 </dev/null
  for a in $hp; do if grep -qE "^$a +HEADER_POLICY" $G/head/grade_strict.log; then echo $a >> $G/HDR_AS_HEAD.txt; grep -E "^$a +[A-Z_]+(\([0-9v]+\))? +(PASS|FAIL|LINK_FAIL|TCC_FAIL|-) " $G/new/grade_hp.log >> $G/new/grade.log; fi; done
  rm -rf $G/wheadstrict
fi
# test fallback: rows that grade but whose landed test does not pass against the new object take Codex's test (once)
if [ ! -f $G/TESTPASS2 ]; then
  ft=$(grep -E '^[0-9a-f]{8} +(MATCH|RELOCATION_MATCH) +(FAIL|LINK_FAIL|TCC_FAIL|-) ' $G/new/grade.log | awk '{print $1}')
  touch $G/TESTPASS2
  if [ -n "$ft" ]; then mkdir -p $G/codextest; for a in $ft; do [ -f $G/ovr/${a}_test.cpp ] || touch $G/codextest/$a; done; python3 $T/grp.py prep $G > /dev/null; exec $T/grade.sh $G; fi
fi
LANDVERIFY_WORK=$G/whead timeout 7200 python3 $L/vland.py $G/head/payload.json $G/head/oracle.tsv --recheck-landed > $G/head/grade.log 2>&1 </dev/null
python3 $T/cmp.py $G > /dev/null 2>&1; python3 $T/pairs.py $G new; python3 $T/pairs.py $G head
