#!/usr/bin/env bash
# prelist483.sh <label> <addr-file> [new-batch]: clang precheck (nf.py pre) of the HEAD source of every address in the file (and, with a
# batch, of batches/<b>/rows/<a>.cpp and the landed test); results in work/pre.log; writes work/pre_<label>.done.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w22/agentNF488; cd $W
source $S/wine/env.sh >/dev/null 2>&1; export PYTHONDONTWRITEBYTECODE=1
for a in $(cat $2); do
  h=$(python3 -c "import sys;sys.path.insert(0,'tools');import nf;print(nf.src_of('$a'))")
  timeout 300 python3 tools/nf.py pre ${1}_head_$a $h
  if [ -n "${3:-}" ]; then
    timeout 300 python3 tools/nf.py pre ${1}_new_$a $W/batches/$3/rows/$a.cpp
    t=$(python3 -c "import sys;sys.path.insert(0,'tools');import nf;print(nf.test_of('$a') or '')"); [ -n "$t" ] && [ -f "$t" ] && timeout 300 python3 tools/nf.py pre ${1}_test_$a $t nowchar
  fi
done
echo done > work/pre_$1.done
