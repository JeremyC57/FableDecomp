#!/bin/bash
# ship.sh KIT PENDING_DIR TAG "queue commit subject" [force]: kitcheck + new-local-model check, then commit_kit_wt + queue (QK_PLAN=LF).
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; K=$1; D=$2; T=$3; SUBJ=$4; MODE=$5; KD=$S/codex_review/kits/$K
[ -n "$SUBJ" ] || { echo "REFUSED: empty subject"; exit 1; }
case "$D" in rebuild/candidates/manual/pending/*) ;; *) echo "REFUSED: PENDING_DIR must start with rebuild/candidates/manual/pending/ (got $D)"; exit 1;; esac
out=$(bash $S/kitcheck.sh $K 2>&1); echo "$out" | grep -v '^[<>]' | grep -vE '^[0-9a-f]+[acd][0-9,]+$' | head -12 | cut -c1-180
bad=0
if echo "$out" | grep -q "gates_pass: 1"; then ONE=; elif grep -q "KIT_${K^^}_PRECHECK_PASS" $KD/logs/precheck.log 2>/dev/null; then ONE=1; echo "ONE_GATE kit: pre-check passed; the full gate runs at landing"; tail -1 $KD/logs/kit_tests.log 2>/dev/null | grep -q "^KIT_TESTS .* 0 not PASS" || { echo "STOP: no clean logs/kit_tests.log (run kit_tests.py)"; bad=1; }   # owner 2026-12-21
else echo "STOP: neither GATES_PASS nor PRECHECK_PASS"; bad=1; fi
echo "$out" | grep -qE "STALE|^BAD |^SCRATCH |^ASM\? " && { echo "STOP: stale/bad/scratch/asm"; bad=1; }
# new local class models (struct/class definitions with a body, anywhere on a line, comments off) not present in HEAD
localmodels() { sed -E 's://.*$::' | grep -oE '(^|[^A-Za-z0-9_<,])(struct|class) +[A-Za-z_][A-Za-z0-9_]*\s*(:[^:{;][^{;]*)?\{' | sed -E 's/^.*(struct|class) +([A-Za-z0-9_]+).*/\2/' | sort -u; }
cd /home/user/FableDecomp; git fetch -q origin FullDecomp
bad=${bad:-0}
for f in $(cd $KD/stage && find rebuild/src -name '*.cpp' 2>/dev/null); do
  new=$(localmodels < $KD/stage/$f)
  old=$(git show refs/remotes/origin/FullDecomp:$f 2>/dev/null | localmodels)
  add=$(comm -23 <(echo "$new") <(echo "$old") | grep -v '^$'); [ -n "$add" ] && { echo "NEW LOCAL MODEL in $f: $(echo $add)"; NEWMODELS="$NEWMODELS $add"; for c in $add; do h=$(ls rebuild/include/engine/$c.h rebuild/include/engine/*_$c.h 2>/dev/null | head -1); [ -n "$h" ] && { if [ -n "$SHIP_HDRMODEL_OK" ] && grep -qP "^[0-9a-fA-Fx]+\t$c\t" $KD/LOCAL_MODEL_CLEANUP.tsv 2>/dev/null; then echo "  ^ owner cleanup exception (LOCAL_MODEL_CLEANUP.tsv lists $c)"; else echo "  ^ STOP: shared header $h exists for $c"; bad=1; fi; }; done; }
done
# (2026-12-23, GEN_TICK_1 changed libpk/CSoundEventManager.h, which account B had claimed, and B_STRONG_31B had to be built again) no kit of ours may replace a
# header or a row source that B holds. A kit with tag b is B's own. SHIP_CLAIM_OK=1 passes after B has agreed.
claims_of_b() { git show refs/remotes/origin/FullDecomp-B:rebuild/candidates/manual/COORDINATION_CLAIMS.tsv 2>/dev/null | awk -F'\t' '$2=="B" && $5=="claimed"' > $1.b; [ -s $1.b ] || { echo "no claims of B could be read"; return; }
  while read -r f; do case "$f" in rebuild/include/*) k=$f;; *) k=$(basename "$f" | grep -oE '[0-9a-f]{8}\.cpp$' | cut -c1-8);; esac
    [ -n "$k" ] && grep -iF -- "$k" $1.b | awk -F'\t' -v k="$k" '{print k "\t" $1 "\t" $6}'; done < $1; }
if [ "$T" != b ]; then git fetch -q origin FullDecomp-B; CL=$(mktemp -d); (cd $KD/stage && find rebuild/include rebuild/src -type f 2>/dev/null) > $CL/f; cb=$(claims_of_b $CL/f); rm -r -- "$CL"
  [ -z "$cb" ] || { echo "$cb" | cut -c1-200 | head -12; echo "STOP: account B has claimed a header or row of this kit (override SHIP_CLAIM_OK=1 after B has agreed)"; [ "$SHIP_CLAIM_OK" = 1 ] || bad=1; }; fi
# (2026-12-23) a compiler-generated destructor is no rule 3 home (EXTRA_RULES 2026-12-19, owner): SHIP_GENDTOR=<address>, set after review, passes when every
# differing copy that DIFFCOPY_OK.txt lists belongs to that one home, a destructor, and the README says that it becomes compiler-generated
gendtor_only() { [ -n "$SHIP_GENDTOR" ] && [ -s $KD/DIFFCOPY_OK.txt ] || return 1; local h; h=$(grep -oE '^- home 0x[0-9A-Fa-f]{8} [^ ]+' $KD/DIFFCOPY_OK.txt)
  [ "$(echo "$h" | grep -c .)" -ge 1 ] && [ -z "$(echo "$h" | grep -viE "^- home 0x$SHIP_GENDTOR \?\?1")" ] && grep -qiE "0x$SHIP_GENDTOR becomes compiler-generated" $KD/README.md && echo "  GENDTOR 0x$SHIP_GENDTOR: $(echo "$h" | wc -l) home line(s), owner decision 2026-12-19"; }
# (2026-12-23, owner "Allow unused copies", EXTRA_RULES) SHIP_UNUSED_OK=1, set after review: a rule 3 kit may leave differing copies that step 6b itself lists as
# pre-existing outside copies (at HEAD under the same name, unchanged, referred to by nothing). A copy that code uses (DIFFCOPY_REF.tsv) is never covered.
unused_only() { [ "$SHIP_UNUSED_OK" = 1 ] && [ -s $KD/DIFFCOPY_OK.txt ] && [ ! -s $KD/DIFFCOPY_REF.tsv ] || return 1; local d i o
  d=$(echo "$ns" | grep -oE '[0-9]+ define the self' | cut -d' ' -f1); i=$(echo "$ns" | grep -oE '[0-9]+ identical pick-any' | cut -d' ' -f1); o=$(echo "$ns" | grep -oE '[0-9]+ pre-existing outside copies' | cut -d' ' -f1)
  echo "$ns" | grep -q ', 0 T3 pick-any debt' && [ -n "$d" ] && [ -n "$i" ] && [ -n "$o" ] && [ "$d" -eq $((i + o)) ] && echo "  UNUSED COPIES: $o of $d definers, allowed by the owner's rule of 2026-12-23"; }
# rule 3 home-change kits: every new-self definer must be an identical pick-any copy, and the README lists the homes
if grep -iE "rule 3 pilot|pick-any home|address-of scaffolding|Option S thin|home change" $KD/README.md | grep -viqE "not rule 3|not a home change|no home change|not a rule 3|home changes?[.:]?\*{0,2} *none"; then
  ns=$(grep -h "new-self check" $KD/logs/land_check.log | tail -1)
  echo "RULE3 KIT: ${ns:0:200}"
  [ -n "$ONE" ] || echo "$ns" | grep -qE "([0-9]+) define the self: \1 identical pick-any copies, 0 T3" || echo "$ns" | grep -qE " 0 define the self" || gendtor_only || unused_only || { echo "STOP: rule 3 kit whose step 6b new-self definers are not all identical pick-any copies"; bad=1; }
  grep -qiE "home( change)?s?.{0,80}(0x)?[0-9A-Fa-f]{8}|(each|the|[a-z]+) (rows?|selfs?|selves) becomes? the pick-any homes?" $KD/README.md || { echo "STOP: rule 3 kit README does not list its home(s)"; bad=1; }
  grep -qiE "gthin|deleting destructor home" $KD/README.md && echo "NOTE: gthin shape: only the 5-home mini-pilot is allowed until main rules"
fi
# every kit: a new self with a differing (non-identical) definer must be explained to main before it lands
ns2=$(grep -h "new-self check.* define the self" $KD/logs/land_check.log $KD/logs/*6b*.log $KD/logs/*scan*.log $KD/logs/*strongdef*.log 2>/dev/null | tail -1)   # one-gate kits: the builder's scan log
if echo "$ns2" | grep -qE "([0-9]+) define the self: ([0-9]+) identical"; then
  set -- $(echo "$ns2" | sed -E 's/.* ([0-9]+) define the self: ([0-9]+) identical.*/\1 \2/')
  [ "$1" != "$2" ] && { echo "STOP: 6b reads $1 definers of the new self but only $2 identical; read OUTSIDE_COPIES / COMDAT_CMP before queueing (override SHIP_DIFFCOPY_OK=1 after review)"; [ -z "$SHIP_DIFFCOPY_OK" ] && [ ! -s $KD/DIFFCOPY_OK.txt ] && bad=1; }
fi
dup=$(echo "$NEWMODELS" | tr ' ' '\n' | grep -v '^$' | sort | uniq -d)
if [ -n "$dup" ]; then
  # owner 2026-12-21 (EXTRA_RULES, after the FZ2 review): template-instance generator rows may carry their binder's row-local models, marked for cleanup; two instances of one family then share a model
  if [ -n "$SHIP_TINST_OK" ] && [ -s $KD/LOCAL_MODEL_CLEANUP.tsv ] && grep -q "FZ2 template-instance" $KD/README.md; then echo "NOTE: template-instance kit, models carried in two or more files: $(echo $dup)" | cut -c1-300
  # advisor ruling 2026-12-21 (deleting destructors, point 3): a generated link-only row drops the wrong real class token, so its model is the neutral stand-in T
  elif [ -n "$SHIP_GENT_OK" ] && [ "$(echo $dup)" = T ] && python3 - $KD <<'PY'
import sys,os,re
k=sys.argv[1]; g={l.split('\t')[1].lower().replace('0x','')[-8:] for l in open(k+'/DESCRIPTIVE.tsv') if 'generated:link-only' in l}; bad=[]
for r,_,fs in os.walk(k+'/stage/rebuild/src/compiled'):
    for f in fs:
        if f.endswith('.cpp') and re.search(r'^\s*(class|struct) T\b',open(os.path.join(r,f),errors='replace').read(),re.M) and f[-12:-4] not in g: bad.append(f)
if bad: print('T model outside the generated rows:',bad[:5])
sys.exit(1 if bad else 0)
PY
  then echo "NOTE: generated link-only rows share the neutral stand-in class T (advisor ruling 2026-12-21)"
  else echo "STOP: the same class is modelled locally in two or more files: $(echo $dup) (one shared model, or a guarded opt-in)"; bad=1; fi
fi
[ -n "$(echo $NEWMODELS)" ] && [ -z "$SHIP_LOCALMODEL_OK" ] && { echo "STOP: new row-local class models ($(echo $NEWMODELS)); check each against rebuild/include (a view of a class that has a header, e.g. XNative over CX, is not allowed) then override SHIP_LOCALMODEL_OK=1"; bad=1; }
# a generated link-only name is refused where the retail class table and a PDB give the real one (slot_name_check.py; no force)
if grep -q 'generated:link-only' $KD/DESCRIPTIVE.tsv 2>/dev/null; then
  FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe" python3 $S/lfc/slot_name_check.py $KD | cut -c1-240; [ ${PIPESTATUS[0]} = 0 ] || { echo "STOP: slot_name_check"; exit 1; }
fi
[ $bad = 1 ] && [ "$MODE" != force ] && exit 1
[ "$MODE" = dry ] && exit 0
[ -n "$ONE" ] && echo "pre-checked by the builder; full gate at landing" > $KD/ONE_GATE
export QK_PLAN=LF; bash $S/commit_kit_wt.sh $K $D $T "$SUBJ" 2>&1 | tail -2
