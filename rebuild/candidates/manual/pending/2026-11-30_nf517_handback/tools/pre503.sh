#!/usr/bin/env bash
# pre503.sh <b>: clang precheck of every row of batch <b>: HEAD source, NEW row (include tree = the batch sandbox), landed test -> work/pre_<b>.log
: ${S:?}; W=$S/w22/agentNF517; b=$1; cd $W; R=/home/user/FableDecomp; V=$W/work/th_$b; [ -d $V ] || V=$W/work/${2:-th}_$b
for a in $(cat batches/$b/rows.txt); do
  h=$(python3 -c "import sys;sys.path.insert(0,'tools');import nf;print(nf.src_of('$a'))"); t=$(python3 -c "import sys;sys.path.insert(0,'tools');import nf;print(nf.test_of('$a') or '')")
  python3 tools/nf.py pre H_$a $h nowchar
  NF_TREE=$V/root/rebuild/include python3 tools/nf.py pre N_$a $W/batches/$b/rows/$a.cpp nowchar
  [ -n "$t" ] && [ -f "$t" ] && python3 tools/nf.py pre T_$a $t nowchar
done > work/pre_$b.log 2>&1
