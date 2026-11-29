#!/usr/bin/env bash
# queue2_508.sh: NF508 RHP8-6 definer links (deflink506 inputs, expectation stated first; deflink504 links) per batch, serially.
: ${S:?}; W=$S/w22/agentNF509; cd $W; export S PYTHONDONTWRITEBYTECODE=1
for b in ${DEFLINK_BATCHES:-TAV V6}; do
  python3 tools/deflink506.py $b $(cat work/dl_extra_$b.txt 2>/dev/null) > work/deflink506_$b.out 2>&1
  bash tools/deflink504.sh $b "$(head -1 work/deflink_$b.args)" $(tail -n +2 work/deflink_$b.args | tr '\n' ' ') > work/deflink_$b.out 2>&1
  mv evidence/link_${b}_def.txt evidence/link_${b}_plant.txt batches/$b/evidence/ 2>/dev/null
done
echo done > work/queue2.done
