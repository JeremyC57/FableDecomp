#!/bin/bash
# test_p4b_tools_proc2.sh WT [OUT] : P4B_TOOLS_PROC2's fast test at the tip (P4B_TOOLS_PROC applied). WT is a clean worktree at
# origin/FullDecomp. The patches are applied, then: (S) the static checks; (A) the 17 P lines regenerated (einit_proc/lines.py) and the
# 17 pairs staged as a pair kit stages them (stage_pairs2.py: thin thunks, the 16 stand-in table deletes, the descriptive retirements, NO
# table add), initializers and thunks compiled; (B) gate step 4p (kit/einit_proc_anchor.py) appends the 17 P lines and the 17 EINIT_THUNKS
# lines it measures, plus the thunk-only and add-only paths; (C) EINIT_THUNKS negatives, each stopping with both oracles untouched;
# (D) the full naming_status dump diffs: the tracker before / after the patch (no tracker change), the staged state with the P lines only,
# and the staged state with both (51 = EXPECTED_MOVES_17.tsv). Everything is put back at the end. Needs $S. Last line
# P4B_TOOLS_PROC2_TEST_PASS / _FAIL.
set -u -o pipefail
: "${S:?set S}"; WT=$(cd "$1" && pwd); HERE=$(cd "$(dirname "$0")" && pwd); OUT=${2:-$(mktemp -d)}; rm -rf "$OUT"; mkdir -p "$OUT"; OUT=$(cd "$OUT" && pwd)
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$WT W=$WT PYTHONDONTWRITEBYTECODE=1
cd "$WT"; echo "FABLE_ROOT=$FABLE_ROOT  tip=$(git rev-parse --short=10 HEAD)  out=$OUT"
K=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit; LT=tools/decomp_pipeline/linux_lane/lane_tools; EP=$LT/coordinator/einit_proc
O=rebuild/oracles/einit_anchors.tsv; OT=rebuild/oracles/einit_thunks.tsv; DN=rebuild/oracles/descriptive_names.tsv; NS=tools/decomp_pipeline/naming_status.py
[ -z "$(git status --porcelain -- tools rebuild)" ] || { echo "worktree not clean"; echo P4B_TOOLS_PROC2_TEST_FAIL; exit 1; }
fail=0; ok() { echo "PASS  $*"; }; bad() { echo "FAIL  $*"; fail=1; }
trk() { mkdir -p $OUT/$1; python3 $NS --out $OUT/$1 --dump-rec $OUT/$1.json > $OUT/$1.log 2>&1 || bad "tracker $1"; }
echo "--- (D0) tracker at the tip, before the patch"; trk base_tip
for p in "$HERE"/patches/*.patch; do git apply --check "$p" && git apply "$p" && echo "applied $(basename $p)" || { bad "apply $p"; echo P4B_TOOLS_PROC2_TEST_FAIL; exit 1; }; done
trap 'cd "$WT"; git reset -q --hard; git clean -fdq -- rebuild tools; echo "tree reset, patches reversed"' EXIT
# (S)
python3 -c "import ast; ast.parse(open('$K/einit_proc_anchor.py').read())" && bash -n $K/land_check.sh && ok "S1 einit_proc_anchor.py and land_check.sh parse" || bad "S1 syntax"
[ -z "$(git diff --name-only | grep -v -e "^$K/einit_proc_anchor.py$" -e "^$K/land_check.sh$")" ] && git diff --quiet -- $NS \
  && ok "S2 the patches touch only einit_proc_anchor.py and land_check.sh (naming_status.py unchanged: no tracker change)" || bad "S2 files touched: $(git diff --name-only | tr '\n' ' ')"
n4=$(grep -n '^step 4$' $K/land_check.sh | cut -d: -f1); nw=$(grep -n '^step 4w$' $K/land_check.sh | cut -d: -f1); np=$(grep -n '^step 4p$' $K/land_check.sh | cut -d: -f1); n8=$(grep -n '^step 8$' $K/land_check.sh | cut -d: -f1)
[ "$n4" -lt "$nw" ] && [ "$nw" -lt "$np" ] && [ "$np" -lt "$n8" ] && grep -q 'datum_witness.py einit_proc_anchor.py; do' $K/land_check.sh && [ "$(grep -c 'einit_proc_anchor.py \$NR' $K/land_check.sh)" = 1 ] \
  && ok "S3 step 4p still sits after 4 and 4w and before 8 ($n4 < $nw < $np < $n8); one call; no new helper" || bad "S3 step order"
echo "--- (D1) tracker with the patch only"; trk d1
python3 $HERE/recdiff.py $OUT/base_tip $OUT/d1 > $OUT/diff1.txt; [ $? = 0 ] && grep -q '^records changed: 0 (status moves 0)' $OUT/diff1.txt && [ -z "$(grep '^FILE' $OUT/diff1.txt | grep -v ': 0 lines differ')" ] \
  && ok "D1 dump diff 1, patch only: 0 records change and no output file differs" || bad "D1 $(head -3 $OUT/diff1.txt)"
# (A) the P lines and the staged pairs
echo "--- (A) lines and staged pairs"
python3 $EP/lines.py $OUT/gen > /dev/null 2>&1; nl=$(grep -c '^0' $OUT/gen/EINIT_ANCHORS.tsv)
[ "$nl" = 17 ] && ok "A1 lines.py: $nl P lines at the tip" || bad "A1 lines.py gave $nl lines"
h0=$(git hash-object $O); ht0=$(git hash-object $OT)
python3 $HERE/stage_pairs2.py $OUT/gen/EINIT_ANCHORS.tsv $OUT/gen/P3_IDENTITY.pass2.tsv $OUT/k $OUT/run > $OUT/stage.log 2>&1 || bad "A2 stage_pairs2 $(tail -3 $OUT/stage.log)"
[ "$(grep -c '^PAIR' $OUT/stage.log)" = 17 ] && [ "$(grep '^PAIR' $OUT/stage.log | grep -c 'stand-in deleted ?g_AutoTinyThunkObject_')" = 16 ] \
  && ok "A2 17 pairs staged: thin thunks, 16 stand-in deletes (SClockTurnAnim's thunk keeps its variant), $(awk '{s+=$NF} END{print s}' $OUT/stage.log) descriptive lines retired, 34 objects" || bad "A2"
cp $O $OUT/O0; cp $OT $OUT/OT0
# the thunk addresses come from step 4p's own measurement: run the P lines alone, read EINIT_PROC.txt, put the oracle back
cp -r $OUT/k $OUT/k_ponly; python3 $K/einit_proc_anchor.py $OUT/k_ponly $OUT/run > $OUT/ponly.log 2>&1; rc=$?
[ $rc = 0 ] && grep -q '17 added' $OUT/ponly.log && grep -q 'einit thunks: none' $OUT/ponly.log && cmp -s $OT $OUT/OT0 && ok "B0 P lines alone (anchors-only kit): 17 added, einit_thunks.tsv untouched" || bad "B0 (rc=$rc) $(tail -3 $OUT/ponly.log)"
cp $OUT/run/EINIT_PROC.txt $OUT/EINIT_PROC_ponly.txt; cp $OUT/O0 $O
{ head -1 $OT; awk -F'\t' 'NR>1{print $1"\t"$4}' $OUT/EINIT_PROC_ponly.txt | while IFS=$'\t' read r t; do
    printf '%s\t%s\t%s\t%s\n' $r $t "$(python3 -c "import sys; sys.path.insert(0,'tools/decomp_pipeline'); sys.dont_write_bytecode=True; import naming_status as N; print(N.row_sha1(N.landed_rows()['$r']['Source']))")" \
      "P4B_TOOLS_PROC2: the Option S thin _\$E2 thunk of the P-anchored initializer (step 4p measured: _\$E1 -> _\$E2 = $t)"; done; } > $OUT/k/EINIT_THUNKS.tsv
cp $OUT/k/EINIT_THUNKS.tsv $OUT/EINIT_THUNKS_measured.tsv
# (B) the positive: both files, one kit
ep() { python3 $K/einit_proc_anchor.py $OUT/$1 $OUT/run > $OUT/$1.log 2>&1; echo $?; }
echo "--- (B) step 4p positive"
rc=$(ep k); [ "$rc" = 0 ] && grep -q 'einit proc anchors: 17 added' $OUT/k.log && grep -q 'einit thunks: 17 added' $OUT/k.log \
  && [ "$(git diff -U0 -- $OT | grep -c '^+0')" = 17 ] && [ "$(git diff -U0 -- $OT | grep -c '^-[^-]')" = 0 ] && [ "$(git diff -U0 -- $O | grep -c '^+0.*	P	')" = 17 ] \
  && ok "B1 17 P lines and 17 EINIT_THUNKS lines measured and appended; nothing removed" || bad "B1 (rc=$rc) $(tail -4 $OUT/k.log)"
cp $O $OUT/O_both; cp $OT $OUT/OT_both
rc=$(ep k); [ "$rc" = 0 ] && grep -q 'einit thunks: 0 added, 0 refreshed, 17 already present' $OUT/k.log && cmp -s $OT $OUT/OT_both && cmp -s $O $OUT/O_both \
  && ok "B2 rerun: 17 + 17 already present, both oracles unchanged" || bad "B2 (rc=$rc) $(tail -2 $OUT/k.log)"
# B3 thunk-only kit: the P lines already in the oracle (anchors written by an earlier kit), only EINIT_THUNKS in this one
cp $OUT/O_both $O; cp $OUT/OT0 $OT; cp -r $OUT/k $OUT/k_tonly; rm $OUT/k_tonly/EINIT_ANCHORS.tsv
rc=$(ep k_tonly); [ "$rc" = 0 ] && grep -q 'einit proc anchors: none' $OUT/k_tonly.log && grep -q 'einit thunks: 17 added' $OUT/k_tonly.log && cmp -s $OT $OUT/OT_both \
  && ok "B3 thunk-only kit with the P lines already in the oracle (each re-checked now): 17 added, same oracle as B1" || bad "B3 (rc=$rc) $(tail -3 $OUT/k_tonly.log)"
# B4 neither file: no-op
mkdir -p $OUT/k_none; cp $OUT/k/FILES.tsv $OUT/k/OPTION_S.tsv $OUT/k_none/; cp $OUT/OT0 $OT; cp $OUT/O0 $O
rc=$(ep k_none); [ "$rc" = 0 ] && grep -q 'einit proc anchors: none; einit thunks: none' $OUT/k_none.log && cmp -s $OT $OUT/OT0 && cmp -s $O $OUT/O0 && ok "B4 neither file: no-op" || bad "B4 (rc=$rc)"
# (C) negatives. Each kit: the 17 P lines plus EINIT_THUNKS lines with one change; the run must stop and leave BOTH oracles as they were.
echo "--- (C) EINIT_THUNKS negatives"
neg() { # neg ID "expected reason" "description" ; kit $OUT/n_ID prepared by the caller
  cp $OUT/O0 $O; cp $OUT/OT0 $OT; local rc; rc=$(ep n_$1)
  if [ "$rc" = 1 ] && cat $OUT/n_$1.log $OUT/run/EINIT_THUNKS.txt | grep -qF -- "$2" && cmp -s $O $OUT/O0 && cmp -s $OT $OUT/OT0 && grep -q 'nothing written' $OUT/n_$1.log; then ok "C$1 $3: stop ($2), both oracles untouched"
  else bad "C$1 $3 (rc=$rc) $(grep -m2 STOP $OUT/n_$1.log | cut -c1-240)"; fi; }
mkn() { rm -rf $OUT/n_$1; cp -r $OUT/k $OUT/n_$1; }
SC=0121ed40; SCT=01229a00; CW=0121ed90; CWT=01229a40
row() { grep "^$1	" $OUT/EINIT_THUNKS_measured.tsv; }
# 1 wrong thunk address: SClockTurnAnim's line names CLOCKWISE_90's thunk (a real staged thunk; the relocation says 01229a00)
mkn 1; awk -F'\t' -v OFS='\t' -v r=$SC -v t=$CWT '$1==r{$2=t} {print}' $OUT/EINIT_THUNKS_measured.tsv | grep -v "^$CW	" > $OUT/n_1/EINIT_THUNKS.tsv
neg 1 "_\$E1 relocation to _\$E2 resolves to $SCT, not the line's thunk $CWT" "wrong thunk address"
# 2 thunk not a kit row: the thunk's source is not staged by the kit (FILES.tsv without it)
mkn 2; grep -v "01229a00" $OUT/k/FILES.tsv > $OUT/n_2/FILES.tsv; neg 2 "the thunk is not a kit row" "thunk not a kit row (FILES.tsv does not stage it)"
mkn 2b; grep -v "^$SCT" $OUT/run/rows.txt > $OUT/rows_2b; cp $OUT/run/rows.txt $OUT/rows_keep; cp $OUT/rows_2b $OUT/run/rows.txt
neg 2b "the thunk is not a kit row" "thunk not in rows.txt (not a kit row or owner)"; cp $OUT/rows_keep $OUT/run/rows.txt
# 3 not Option S: (a) no OPTION_S line; (b) the thunk still the stand-in (real: the tip's text of 0x01229A50, compiled)
mkn 3a; grep -v "^$SCT" $OUT/k/OPTION_S.tsv > $OUT/n_3a/OPTION_S.tsv; neg 3a "OPTION_S.tsv does not name the initializer" "no OPTION_S line"
mkn 3b; f=$(grep -A3 "Address = '01229a50'" rebuild/build_candidates.ps1 | grep '  Source' | sed "s/.*= '//;s/'.*//"); cp rebuild/src/compiled/$f $OUT/thin_keep
git show HEAD:rebuild/src/compiled/$f > rebuild/src/compiled/$f; mv $OUT/run/lv/01/22/01229a50/01229a50.obj $OUT/obj_keep
python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$f $OUT/run/lv/01/22/01229a50/01229a50.obj > /dev/null 2>&1
neg 3b "the thunk's source is not one #include of the initializer's file" "thunk still the stand-in (real tip text, no include)"
cp $OUT/thin_keep rebuild/src/compiled/$f; mv $OUT/obj_keep $OUT/run/lv/01/22/01229a50/01229a50.obj
# 4 sha mismatch
mkn 4; awk -F'\t' -v OFS='\t' -v r=$SC '$1==r{$3="0000000000000000000000000000000000000000"} {print}' $OUT/EINIT_THUNKS_measured.tsv > $OUT/n_4/EINIT_THUNKS.tsv
neg 4 "row_sha1 000000000000 != the initializer's now" "row_sha1 mismatch"
# 5 initializer not P-anchored: (a) its P line left out of the kit and absent from the oracle; (b) an I-anchored initializer (real: 0x0121A2DC,
#   whose NF502 line 0x0121A2DC -> 0x01228AF1 the oracle already has), compiled and listed as an owner
mkn 5a; grep -v "^$SC	" $OUT/k/EINIT_ANCHORS.tsv > $OUT/n_5a/EINIT_ANCHORS.tsv; neg 5a "not P-anchored: no P line for the row" "initializer not P-anchored (no P line)"
mkn 5b; a=0121a2dc; mkdir -p $OUT/run/lv/01/21/$a; python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$(grep -A3 "Address = '$a'" rebuild/build_candidates.ps1 | grep '  Source' | sed "s/.*= '//;s/'.*//") $OUT/run/lv/01/21/$a/$a.obj > /dev/null 2>&1
cp $OUT/run/rows.txt $OUT/rows_keep; echo $a >> $OUT/run/rows.txt; grep "^$a	" $OT >> $OUT/n_5b/EINIT_THUNKS.tsv
neg 5b "not P-anchored: no P line for the row" "an I-anchored initializer (real 0x0121A2DC)"; cp $OUT/rows_keep $OUT/run/rows.txt
# 6 add-only: against the oracle after B1 (the 17 lines present)
negb() { cp $OUT/O_both $O; cp $OUT/OT_both $OT; local rc; rc=$(ep n_$1)
  if [ "$rc" = 1 ] && cat $OUT/n_$1.log $OUT/run/EINIT_THUNKS.txt | grep -qF -- "$2" && cmp -s $O $OUT/O_both && cmp -s $OT $OUT/OT_both; then ok "C$1 $3: stop ($2), both oracles untouched"
  else bad "C$1 $3 (rc=$rc) $(grep -m2 STOP $OUT/n_$1.log | cut -c1-240)"; fi; }
mkn 6a; awk -F'\t' -v OFS='\t' -v r=$SC '$1==r{$4="rewritten note"} {print}' $OUT/EINIT_THUNKS_measured.tsv > $OUT/n_6a/EINIT_THUNKS.tsv
negb 6a "rewrite: the oracle line has another note" "rewrite of an existing line (note)"
mkn 6b; { head -1 $OT; printf '%s\t%s\t%s\tcollision\n' $SC 01228af1 "$(row $SC | cut -f3)"; } > $OUT/n_6b/EINIT_THUNKS.tsv
negb 6b "rewrite: the oracle already has" "rewrite of an existing line (row and thunk each already in the oracle; thunk = NF502's 0x01228AF1)"
mkn 6c; awk -F'\t' -v OFS='\t' -v r=$SC '$1==r{$3="1111111111111111111111111111111111111111"} {print}' $OUT/EINIT_THUNKS_measured.tsv > $OUT/n_6c/EINIT_THUNKS.tsv
negb 6c "row_sha1 111111111111" "a row_sha1 change of an existing line"
# 7 duplicates
mkn 7a; { cat $OUT/EINIT_THUNKS_measured.tsv; row $SC; } > $OUT/n_7a/EINIT_THUNKS.tsv; neg 7a "duplicate row in the kit" "duplicate line"
mkn 7b; { cat $OUT/EINIT_THUNKS_measured.tsv; printf '%s\t%s\t%s\tdup thunk\n' $CW $SCT "$(row $CW | cut -f3)"; } > $OUT/n_7b/EINIT_THUNKS.tsv; neg 7b "duplicate thunk in the kit" "one thunk under two rows"
# 8 header, 9 one bad thunk line beside 17 good P lines and 16 good thunk lines: nothing written (the P lines are not appended either)
mkn 8; sed -i '1s/note/basis/' $OUT/n_8/EINIT_THUNKS.tsv; cp $OUT/O0 $O; cp $OUT/OT0 $OT; rc=$(ep n_8)
[ "$rc" = 1 ] && grep -q 'EINIT_THUNKS.tsv header is not the oracle header' $OUT/n_8.log && cmp -s $O $OUT/O0 && cmp -s $OT $OUT/OT0 && ok "C8 a header that is not the oracle's: stop" || bad "C8 (rc=$rc)"
cp $OUT/O0 $O; cp $OUT/OT0 $OT; ep n_4 > /dev/null; [ "$(grep -c 'added' $OUT/run/EINIT_PROC.txt)" = 17 ] && cmp -s $O $OUT/O0 \
  && ok "C9 one write: with 17 passing P lines and one failing thunk line, einit_anchors.tsv is not written either" || bad "C9"
# (D) the dump diffs of the staged state
echo "--- (D) dump diffs"
cp $OUT/O0 $O; cp $OUT/OT0 $OT; rc=$(ep k_ponly); trk d3p     # the staged state with the P lines only (what TOOLS_PROC alone reaches)
cp $OUT/O_both $O; cp $OUT/OT_both $OT; trk d3                 # the staged state with both, as step 4p wrote them
python3 $HERE/recdiff.py $OUT/base_tip $OUT/d3 $HERE/EXPECTED_MOVES_17.tsv > $OUT/diff3.txt; r3=$?
[ $r3 = 0 ] && grep -q '^records changed: 51 (status moves 51); expected 51' $OUT/diff3.txt \
  && ok "D3 dump diff 3, staged pairs + step 4p's lines: exactly the 51 expected moves (17 datums -> agree_proc, 17 initializers and 17 thunks -> agree_std)" || bad "D3 (rc=$r3) $(head -4 $OUT/diff3.txt)"
python3 - $OUT/base_tip.json $OUT/d3.json $HERE/EXPECTED_MOVES_17.tsv <<'PY' > $OUT/d3_kinds.txt
import json, sys, collections
b, a = json.load(open(sys.argv[1])), json.load(open(sys.argv[2])); c = collections.Counter()
for l in open(sys.argv[3]).read().splitlines()[1:]:
    x, f, t, g = l.split('\t'); c[(f, (a.get(x) or {}).get('status'))] += 1
for k, n in sorted(c.items()): print(n, '%s -> %s' % k)
PY
python3 $HERE/recdiff.py $OUT/base_tip $OUT/d3p > $OUT/diff3p.txt
grep -q '^records changed' $OUT/diff3p.txt && ok "D3p the same staged state with the P lines only (no EINIT_THUNKS): $(grep -m1 '^records' $OUT/diff3p.txt); thunks: $(python3 -c "
import json,sys; a=json.load(open('$OUT/d3p.json')); import collections
t=[l.split('\t')[0] for l in open('$HERE/EXPECTED_MOVES_17.tsv').read().splitlines()[1:] if l.split('\t')[1:3]==['split_unknown','agree_std']]
print(dict(collections.Counter(a[x]['status'] for x in t)))")" || bad "D3p"
for f in diff1 diff3 diff3p; do echo "--- $f"; head -22 $OUT/$f.txt | cut -c1-260; done; echo "--- d3 kinds"; cat $OUT/d3_kinds.txt
[ $fail = 0 ] && echo P4B_TOOLS_PROC2_TEST_PASS || echo P4B_TOOLS_PROC2_TEST_FAIL
