#!/bin/bash
# test_p4b_tools_proc.sh WT [OUT] : P4B_TOOLS_PROC's fast test at the tip. WT is a clean worktree at origin/FullDecomp. The patches are applied,
# then: (A) the shared line / datum checks with one-condition negatives (test_predicate.py); (B) the generator reproduces the kit's 17 lines;
# (C) gate step 4p (kit/einit_proc_anchor.py) on real compiled initializer objects, positive and negatives; (D) the tracker's fail-closed
# rule; (E) the three full naming_status dump diffs (recdiff.py): patch only, patch + the 17 lines on the unchanged tip, patch + the staged
# pair-kit state (stage_pairs.py, a measurement fixture), plus the staged state without the patch. Everything is put back at the end
# (patches reversed, tree reset). Needs $S. Last line P4B_TOOLS_PROC_TEST_PASS / _FAIL.
set -u -o pipefail
: "${S:?set S}"; WT=$(cd "$1" && pwd); HERE=$(cd "$(dirname "$0")" && pwd); OUT=${2:-$(mktemp -d)}; rm -rf "$OUT"; mkdir -p "$OUT"
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$WT W=$WT PYTHONDONTWRITEBYTECODE=1
cd "$WT"; echo "FABLE_ROOT=$FABLE_ROOT  tip=$(git rev-parse --short=10 HEAD)  out=$OUT"
K=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit; LT=tools/decomp_pipeline/linux_lane/lane_tools; EP=$LT/coordinator/einit_proc
O=rebuild/oracles/einit_anchors.tsv; DN=rebuild/oracles/descriptive_names.tsv; NS=tools/decomp_pipeline/naming_status.py
[ -z "$(git status --porcelain -- tools rebuild)" ] || { echo "worktree not clean"; echo P4B_TOOLS_PROC_TEST_FAIL; exit 1; }
fail=0; ok() { echo "PASS  $*"; }; bad() { echo "FAIL  $*"; fail=1; }
git show HEAD:$NS > $OUT/naming_status_tip.py
for p in "$HERE"/patches/*.patch; do git apply --check "$p" && git apply "$p" && echo "applied $(basename $p)" || { bad "apply $p"; echo P4B_TOOLS_PROC_TEST_FAIL; exit 1; }; done
trap 'cd "$WT"; git reset -q --hard; git clean -fdq -- rebuild tools; echo "tree reset, patches reversed"' EXIT
python3 -c "import ast;[ast.parse(open(f).read()) for f in ['$NS','$K/einit_proc_anchor.py','$EP/lines.py','$EP/place.py']]" && bash -n $K/land_check.sh \
  && ok "naming_status.py, einit_proc_anchor.py, lines.py, place.py parse; land_check.sh parses" || bad "syntax"
n3=$(grep -n '^step 3$' $K/land_check.sh | cut -d: -f1); n4=$(grep -n '^step 4$' $K/land_check.sh | cut -d: -f1); nw=$(grep -n '^step 4w$' $K/land_check.sh | cut -d: -f1)
np=$(grep -n '^step 4p$' $K/land_check.sh | cut -d: -f1); n8=$(grep -n '^step 8$' $K/land_check.sh | cut -d: -f1)
[ -n "$np" ] && [ "$n3" -lt "$np" ] && [ "$n4" -lt "$np" ] && [ "$nw" -lt "$np" ] && [ "$np" -lt "$n8" ] && grep -q 'datum_witness.py einit_proc_anchor.py; do' $K/land_check.sh \
  && ok "step 4p sits after steps 3, 4 and 4w and before step 8 (lines $n3 < $n4 < $nw < $np < $n8); helper listed" || bad "step order / helper list"
# (A)
echo "--- (A) shared checks"; python3 $HERE/test_predicate.py $HERE/EXPECTED_LINES.tsv | tee $OUT/predicate.log | sed 's/^/    /'; tail -1 $OUT/predicate.log | grep -q PREDICATE_PASS && ok "A shared line / datum checks: every negative rejected for its own condition" || bad "A"
# (B)
echo "--- (B) generator"; python3 $EP/lines.py $OUT/gen > /dev/null 2>&1
cmp -s $OUT/gen/EINIT_ANCHORS.tsv $HERE/EXPECTED_LINES.tsv && ok "B lines.py regenerates the 17 lines byte-equal ($(grep -c '^0' $OUT/gen/EINIT_ANCHORS.tsv) lines; $(grep '^pass' $OUT/gen/LINES.log | tr '\n' ' '))" || { bad "B generator output differs"; diff $OUT/gen/EINIT_ANCHORS.tsv $HERE/EXPECTED_LINES.tsv | head; }
# (C) gate step 4p on compiled initializer objects (SClockTurnAnim positive, EASY_KEY real negative)
echo "--- (C) gate step 4p"
plan() { grep -A3 "Address = '$1'" rebuild/build_candidates.ps1 | grep '  Source' | sed "s/.*= '//;s/'.*//"; }
mkdir -p $OUT/run; printf '0121ed40\n0121a790\n' > $OUT/run/rows.txt
for a in 0121ed40 0121a790; do mkdir -p $OUT/run/lv/${a:0:2}/${a:2:2}/$a; python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$(plan $a) $OUT/run/lv/${a:0:2}/${a:2:2}/$a/$a.obj > /dev/null 2>&1 || bad "cc $a"; done
H=$(head -1 $O)
mk() { rm -rf $OUT/k_$1; mkdir -p $OUT/k_$1; touch $OUT/k_$1/FILES.tsv; { echo "$H"; shift; for r in "$@"; do grep "^$r" $HERE/EXPECTED_LINES.tsv; done; } > $OUT/k_$1/EINIT_ANCHORS.tsv; }
ep() { python3 $K/einit_proc_anchor.py $OUT/k_$1 $OUT/run > $OUT/$1.log 2>&1; echo $?; }
h0=$(git hash-object $O)
mk pos 0121ed40; rc=$(ep pos)
[ "$rc" = 0 ] && grep -q '1 added' $OUT/pos.log && [ "$(git diff -U0 -- $O | grep -c '^+0121ed40	P	')" = 1 ] && [ "$(git diff -U0 -- $O | grep -c '^-[^-]')" = 0 ] \
  && ok "C1 SClockTurnAnim: measured (line check, _\$E1 -> $(awk -F'\t' 'NR==2{print $3", thunk "$4}' $OUT/run/EINIT_PROC.txt), table, no descriptive line) and added; nothing removed" || bad "C1 (rc=$rc) $(tail -2 $OUT/pos.log)"
cp $O $OUT/oracle_after.tsv
rc=$(ep pos); [ "$rc" = 0 ] && cmp -s $O $OUT/oracle_after.tsv && grep -q '0 added, 0 refreshed, 1 already present' $OUT/pos.log && ok "C2 rerun: already present, oracle unchanged" || bad "C2 (rc=$rc)"
# C3 add-only: the same row with another basis (a rewrite of the line just added) and FILES.tsv not touching the row
mk rew; awk -F'\t' -v OFS='\t' 'NR==1{print;next}{$8="rewritten basis"; print}' $HERE/EXPECTED_LINES.tsv | grep -E "^(row|0121ed40)" > $OUT/k_rew/EINIT_ANCHORS.tsv
rc=$(ep rew); [ "$rc" = 1 ] && grep -q 'refresh of a line whose row and included files the kit does not change' $OUT/rew.log && cmp -s $O $OUT/oracle_after.tsv && ok "C3 a rewrite of an existing line (row not changed by the kit): stop, oracle untouched" || bad "C3 (rc=$rc)"
git checkout -q -- $O
mk easy 0121a790; rc=$(ep easy); [ "$rc" = 1 ] && grep -q 'another spelling at 013b8af8' $OUT/easy.log && [ "$(git hash-object $O)" = "$h0" ] && ok "C4 EASY_KEY at the tip (real): stop, another spelling at the datum (the stand-in), oracle untouched" || bad "C4 (rc=$rc) $(tail -1 $OUT/easy.log)"
cp $DN $OUT/dn_keep; printf '013BAD3C\t?SClockTurnAnim@?A0x8bfc7b6f@@3VCCharString@@A\ttest fixture\n' >> $DN
mk dsc 0121ed40; rc=$(ep dsc); cp $OUT/dn_keep $DN; [ "$rc" = 1 ] && grep -q 'descriptive_names.tsv still has a line at the datum 013bad3c' $OUT/dsc.log && ok "C5 a descriptive line still at the datum (synthetic): stop" || bad "C5 (rc=$rc)"
mk row 0121ed40; cp $OUT/run/rows.txt $OUT/rows_keep; echo 0121a790 > $OUT/run/rows.txt; rc=$(ep row); cp $OUT/rows_keep $OUT/run/rows.txt
[ "$rc" = 1 ] && grep -q 'not a kit row or owner' $OUT/row.log && ok "C6 a row that is not a kit row: stop" || bad "C6 (rc=$rc)"
mk sha 0121ed40; awk -F'\t' -v OFS='\t' 'NR==2{$7="0000000000000000000000000000000000000000"} {print}' $OUT/k_sha/EINIT_ANCHORS.tsv > $OUT/t && mv $OUT/t $OUT/k_sha/EINIT_ANCHORS.tsv
rc=$(ep sha); [ "$rc" = 1 ] && grep -q 'row_sha1 000000000000' $OUT/sha.log && ok "C7 a wrong row_sha1: stop" || bad "C7 (rc=$rc)"
mk knd 0121ed40; awk -F'\t' -v OFS='\t' 'NR==2{$2="I"} {print}' $OUT/k_knd/EINIT_ANCHORS.tsv > $OUT/t && mv $OUT/t $OUT/k_knd/EINIT_ANCHORS.tsv
rc=$(ep knd); [ "$rc" = 1 ] && grep -q 'kind I is not P' $OUT/knd.log && ok "C8 a kit line of kind I: stop (only P lines are measured here)" || bad "C8 (rc=$rc)"
mk hdr 0121ed40; sed -i '1s/basis/note/' $OUT/k_hdr/EINIT_ANCHORS.tsv; rc=$(ep hdr); [ "$rc" = 1 ] && grep -q 'header' $OUT/hdr.log && ok "C9 a header that is not the oracle's: stop" || bad "C9 (rc=$rc)"
mk dup 0121ed40 0121ed40; rc=$(ep dup); [ "$rc" = 1 ] && grep -q 'duplicate row in the kit' $OUT/dup.log && ok "C10 a duplicate kit line: stop" || bad "C10 (rc=$rc)"
mk non; rm $OUT/k_non/EINIT_ANCHORS.tsv; rc=$(ep non); [ "$rc" = 0 ] && grep -q 'einit proc anchors: none' $OUT/non.log && [ "$(git hash-object $O)" = "$h0" ] && ok "C11 no EINIT_ANCHORS.tsv: no-op" || bad "C11 (rc=$rc)"
git checkout -q -- $O $DN
# (D) the tracker: fail-closed and the 2-move tip case
echo "--- (D) tracker"
trk() { mkdir -p $OUT/$1; python3 ${2:-$NS} --out $OUT/$1 --dump-rec $OUT/$1.json > $OUT/$1.log 2>&1; }
# the tip's tracker, run from beside the patched one (naming_status finds the tree from its own directory)
cp $OUT/naming_status_tip.py tools/decomp_pipeline/naming_status_tip.py; trk base_tip tools/decomp_pipeline/naming_status_tip.py; rm -f tools/decomp_pipeline/naming_status_tip.py
trk d1; python3 $HERE/recdiff.py $OUT/base_tip $OUT/d1 > $OUT/diff1.txt; r1=$?
[ $r1 = 0 ] && grep -q '^records changed: 0 (status moves 0)' $OUT/diff1.txt && ok "D1 dump diff 1, patch only: 0 records change (files: AGREE_PROC.tsv header, SUMMARY's agree_proc row and done label)" || bad "D1"
tail -n +2 $HERE/EXPECTED_LINES.tsv >> $O; trk d2; git checkout -q -- $O
python3 $HERE/recdiff.py $OUT/base_tip $OUT/d2 > $OUT/diff2.txt
grep -q '^records changed: 2 (status moves 2)' $OUT/diff2.txt && grep -q '0121ed40:standin->agree_std 013bad3c:agree_unverified->agree_proc' $OUT/diff2.txt \
  && ok "D2 dump diff 2, patch + the 17 lines on the unchanged tip: 2 moves (SClockTurnAnim datum and initializer); the other 16 datums keep the stand-in spelling" || bad "D2"
tail -n +2 $HERE/EXPECTED_LINES.tsv >> $O; printf '013BAD3C\t?SClockTurnAnim@?A0x8bfc7b6f@@3VCCharString@@A\ttest fixture\n' >> $DN; trk d2d; git checkout -q -- $O $DN
python3 $HERE/recdiff.py $OUT/base_tip $OUT/d2d > $OUT/diff2d.txt
grep -q '^records changed' $OUT/diff2d.txt && ! grep -q 'agree_proc' <(grep '^REC' $OUT/diff2d.txt) && ! grep -q '0121ed40.*agree_std' $OUT/diff2d.txt && ok "D3 fail-closed: the same with a descriptive line at the datum moves neither the datum nor its initializer to done" || bad "D3"
# (E) staged pair-kit state (measurement fixture), with and without the patch
echo "--- (E) staged pair-kit state"
python3 $HERE/stage_pairs.py $HERE/EXPECTED_LINES.tsv $OUT/gen/P3_IDENTITY.pass2.tsv $OUT/thin > $OUT/stage.log 2>&1 || bad "stage_pairs"
trk d3; cp $OUT/naming_status_tip.py tools/decomp_pipeline/naming_status_tip.py; trk d3n tools/decomp_pipeline/naming_status_tip.py; rm -f tools/decomp_pipeline/naming_status_tip.py
git checkout -q -- rebuild
python3 $HERE/recdiff.py $OUT/base_tip $OUT/d3 $HERE/EXPECTED_MOVES_17.tsv > $OUT/diff3.txt; r3=$?
[ $r3 = 0 ] && grep -q '^records changed: 51 (status moves 51); expected 51' $OUT/diff3.txt && ok "E1 dump diff 3, patch + staged pairs: exactly the 51 expected moves (17 rows x datum, initializer, thunk); $(grep -m1 '^derived' $OUT/diff3.txt | cut -c1-110)" || bad "E1 (rc=$r3)"
python3 $HERE/recdiff.py $OUT/base_tip $OUT/d3n > $OUT/diff3n.txt
grep -q '^records changed' $OUT/diff3n.txt && ! grep -q 'agree_proc' <(grep '^REC' $OUT/diff3n.txt) && ok "E2 the same staged state without the patch: $(grep -m1 '^records' $OUT/diff3n.txt) (thunks -> standin, datums -> agree_unverified; none done)" || bad "E2"
for f in diff1 diff2 diff3 diff3n; do echo "--- $f"; head -24 $OUT/$f.txt | cut -c1-260; done
[ $fail = 0 ] && echo P4B_TOOLS_PROC_TEST_PASS || echo P4B_TOOLS_PROC_TEST_FAIL
