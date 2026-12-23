#!/bin/bash
# orph.sh ENV KIT : steps 0 to 3d (orphaned spellings) of the tree's own land_check.sh, which the pre-check (LAND_PRE=1) leaves out; then it stops.
#   ENV sets S, W, LT and FABLE_KITS_OUT. $W must be your own idle worktree (hold your worktree lock): it is reset before and after.
#   Prints ORPH_PASS KIT, or the orphans and ORPH_STOP. Log: /opt/fable_lane/sr/orph/KIT.log. Not a gate, takes no gate.lock; the shared script is not changed.
source "$1"; K=$2; G=$S/sr/orph; mkdir -p $G; case "$W" in /opt/fable_lane/p9_b[467]/wt*|/opt/fable_lane/wt_b4) ;; *) echo "ORPH_STOP \$W is no builder worktree: $W"; exit 1;; esac; cd "$W" || exit 1; [ -d "$FABLE_KITS_OUT/$K" ] && [ "$W" != "$S/wt_coord" ] || { echo "ORPH_STOP no kit or wrong tree"; exit 1; }
[ -z "$(git status --porcelain -- rebuild ghidra_out docs tools naming)" ] || { echo "ORPH_STOP worktree not clean: save edits first"; exit 3; }
P=$W/rebuild/candidates/manual/pending/orph_check; mkdir -p $P; rm -rf $P/$K; cp -r $FABLE_KITS_OUT/$K $P/$K
python3 - $W/$LT/coordinator/kit/land_check.sh $W/$LT/coordinator/kit/orph_land_check.sh <<'PY'
import sys
t=open(sys.argv[1]).read()
def one(a,b):
    global t
    assert t.count(a)==1,(t.count(a),a); t=t.replace(a,b)
one('if [ "${LAND_PRE:-0}" != 1 ]; then   # 3d:','if true; then   # 3d:')
one('fi   # LAND_PRE (3d)\n','fi   # LAND_PRE (3d)\n[ -z "$ostop" ] || { echo "ORPH_STOP $ostop"; exit 1; }\necho "ORPH_PASS $KIT"; exit 0\n')
open(sys.argv[2],'w').write(t)
PY
nice -n 10 bash $W/$LT/coordinator/kit/orph_land_check.sh $P/$K $G/$K > $G/$K.log 2>&1; rc=$?
grep -P '\t(ORPHAN|COMPILE_FAIL|booked, shape DIFFERENT)$' $G/$K.log | sort -u | head -40; tail -1 $G/$K.log | cut -c1-300; rm -rf $G/$K
git reset -q --hard; git clean -fdq -- rebuild ghidra_out docs tools naming; exit $rc
