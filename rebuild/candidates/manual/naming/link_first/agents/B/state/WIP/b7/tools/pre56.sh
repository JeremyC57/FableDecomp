#!/bin/bash
# pre56.sh KIT : steps 0-3, 3b, 4, 5, 6, 6b of the shared land_check.sh on their own, on the current HEAD of $W (NOT a gate: 3d is skipped, it stops before step 7, takes no gate.lock).
# The text is derived from the tree's land_check.sh each run; the shared script is not changed. $W is reset afterwards.
source /opt/fable_lane/p9_b7.env; K=$1; G=$S/p9_b7/gate; cd $W || exit 1
[ -z "$(git status --porcelain -- rebuild ghidra_out docs tools)" ] || { echo "worktree not clean: save edits first"; exit 3; }
P=$W/rebuild/candidates/manual/pending/2026-12-22_b7; mkdir -p $P; rm -rf $P/$K; cp -r $FABLE_KITS_OUT/$K $P/$K
python3 - $W/$LT/coordinator/kit/land_check.sh $G/pre56_land_check.sh <<'P'
import sys,re
t=open(sys.argv[1]).read()
def one(a,b):
    global t
    assert t.count(a)==1,(t.count(a),a); t=t.replace(a,b)
one('if [ "${LAND_PRE:-0}" != 1 ]; then   # 3d:','ostop=""\nif false; then   # 3d:')
one('\nstep 7\n','\nstep end\necho "PRE56_PASS $KIT (steps 4, 5, 6, 6b; not a gate)"; exit 0\nstep 7\n')
one('python3 $KT/strongdef_check.py $NR','flock /opt/fable_lane/orphan2.lock python3 $KT/strongdef_check.py $NR')
open(sys.argv[2],'w').write(t)
P
nice -n 10 bash $G/pre56_land_check.sh $P/$K $G/pre56_$K > $G/pre56_$K.log 2>&1; echo "rc=$?"; grep -E "^regrade|^pk_all|^vtgate2|no-home pick-any copies gained: |CLASH|DIFFERENT" $G/pre56_$K.log | cut -c1-260; tail -3 $G/pre56_$K.log | cut -c1-300
git -C $W reset -q --hard; git -C $W clean -fdq -- rebuild ghidra_out docs tools naming
