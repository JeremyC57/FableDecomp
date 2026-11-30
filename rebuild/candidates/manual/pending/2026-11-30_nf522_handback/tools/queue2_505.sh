#!/usr/bin/env bash
# queue2_505.sh: NF506 follow-up jobs, serially: V1's name_gate redo (HEAD graded against its old self, namegate505), E1's name_gate on
# the sandbox table with the 3 replace lines applied (NG_ROOT=work/rscat), and the RHP8-6 definer links (deflink505 inputs, deflink504).
: ${S:?}; W=$S/w22/agentNF522; cd $W; source $S/wine/env.sh >/dev/null 2>&1; export S PYTHONDONTWRITEBYTECODE=1; unset TMPDIR TMP
python3 tools/namegate505.py V1 > work/ng_V1_redo.out 2>&1
NG_ROOT=$W/work/rscat python3 tools/namegate505.py E1 > work/ng_E1_cat.out 2>&1
for b in $DEFLINK_BATCHES; do
  ex=""; [ "$b" = F2 ] && ex="00b761d0 00b751f0"; [ "$b" = B2 ] && ex="$(cat work/b2_census.txt)"
  [ "$b" = B2 ] && export DL_WATCH="CTBaseSingleton|CFileInstaller" || unset DL_WATCH
  python3 tools/deflink505.py $b $ex > work/deflink505_$b.out 2>&1
  bash tools/deflink504.sh $b "$(head -1 work/deflink_$b.args)" $(tail -n +2 work/deflink_$b.args | tr '\n' ' ') > work/deflink_$b.out 2>&1
  mv evidence/link_${b}_def.txt evidence/link_${b}_plant.txt batches/$b/evidence/ 2>/dev/null
done
echo done > work/queue2.done
