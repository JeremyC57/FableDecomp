#!/bin/bash
# ship.sh KIT PENDING_DIR TAG "queue commit subject" [force]: kitcheck + new-local-model check, then commit_kit_wt + queue (QK_PLAN=LF).
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; K=$1; D=$2; T=$3; SUBJ=$4; KD=$S/codex_review/kits/$K
out=$(bash $S/kitcheck.sh $K 2>&1); echo "$out" | grep -v '^[<>]' | grep -vE '^[0-9a-f]+[acd][0-9,]+$' | head -12 | cut -c1-180
bad=0
echo "$out" | grep -q "gates_pass: 1" || { echo "STOP: no GATES_PASS"; bad=1; }
echo "$out" | grep -qE "STALE|^BAD |^SCRATCH |^ASM\? " && { echo "STOP: stale/bad/scratch/asm"; bad=1; }
# new local class models (struct/class definitions with a body) not present in HEAD
cd /home/user/FableDecomp; git fetch -q origin FullDecomp
bad=${bad:-0}
for f in $(cd $KD/stage && find rebuild/src -name '*.cpp' 2>/dev/null); do
  new=$(grep -oE '^\s*(struct|class) [A-Za-z_][A-Za-z0-9_]*\s*(:[^{;]*)?\{' $KD/stage/$f | sed -E 's/^\s*(struct|class) ([A-Za-z0-9_]+).*/\2/' | sort -u)
  old=$(git show FETCH_HEAD:$f 2>/dev/null | grep -oE '^\s*(struct|class) [A-Za-z_][A-Za-z0-9_]*\s*(:[^{;]*)?\{' | sed -E 's/^\s*(struct|class) ([A-Za-z0-9_]+).*/\2/' | sort -u)
  add=$(comm -23 <(echo "$new") <(echo "$old") | grep -v '^$'); [ -n "$add" ] && { echo "NEW LOCAL MODEL in $f: $(echo $add)"; for c in $add; do h=$(ls rebuild/include/engine/$c.h rebuild/include/engine/*_$c.h 2>/dev/null | head -1); [ -n "$h" ] && { echo "  ^ STOP: shared header $h exists for $c"; bad=1; }; done; }
done
[ $bad = 1 ] && [ "$5" != force ] && exit 1
[ "$5" = dry ] && exit 0
export QK_PLAN=LF; bash $S/commit_kit_wt.sh $K $D $T "$SUBJ" 2>&1 | tail -2
