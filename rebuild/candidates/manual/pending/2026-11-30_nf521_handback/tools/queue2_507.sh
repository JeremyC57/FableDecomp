#!/usr/bin/env bash
# queue2_507.sh: NF507 serial heavy jobs: the definer-link census objects (tcensus504 dl: the new-name binders / definers outside the
# batches), then the RHP8-6 definer links (deflink506 + deflink504) for Q1, V5, P3. Launch with nohup.
: ${S:?}; W=$S/w22/agentNF521; cd $W; export S PYTHONDONTWRITEBYTECODE=1
bash tools/tcensus504.sh dl $(cat work/tc_dl.txt) > work/tc_dl.out 2>&1
for b in ${DEFLINK_BATCHES:-Q1 V5 P3}; do
  ex=""; unset DL_WATCH
  case $b in
    Q1) ex="00852e10";;
    P3) ex="00413520 00413c50 00414c90 00419d90 0042e3ee 0042f75e 00435530 00634510 00687fd0 009ecf30 012241c0 0122a900"; export DL_WATCH="CTBaseSingleton@VCConsole|CCountedPointer@VCConsole@@";;
  esac
  python3 tools/deflink506.py $b $ex > work/deflink506_$b.out 2>&1
  bash tools/deflink504.sh $b "$(head -1 work/deflink_$b.args)" $(tail -n +2 work/deflink_$b.args | tr '\n' ' ') > work/deflink_$b.out 2>&1
  mv evidence/link_${b}_def.txt evidence/link_${b}_plant.txt batches/$b/evidence/ 2>/dev/null
done
echo done > work/queue2.done
