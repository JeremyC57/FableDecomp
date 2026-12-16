#!/bin/bash
# test_p4b_tools_dw.sh WT KITDIR [OUT] : P4B_TOOLS_DW's fast test at the tip. WT is a clean worktree; KITDIR a pair kit with DATUM_WITNESSES.tsv
# (P4B_EP0). The patches are applied, the kit's files and TABLE_CHANGES are put in the tree, each owner is compiled with cc.py into
# OUT/lv/<aa>/<bb>/<addr>/<addr>.obj (where step 4 leaves the graded object), and datum_witness.py is run on the real lines and on broken
# copies of them. Everything is put back at the end (patches reversed, tree reset). Needs $S. Last line P4B_TOOLS_DW_TEST_PASS / _FAIL.
set -u -o pipefail
: "${S:?set S}"; WT=$(cd "$1" && pwd); KD=$(cd "$2" && pwd); HERE=$(cd "$(dirname "$0")" && pwd); OUT=${3:-$(mktemp -d)}; rm -rf "$OUT"; mkdir -p "$OUT"
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$WT W=$WT PYTHONDONTWRITEBYTECODE=1
cd "$WT"; echo "FABLE_ROOT=$FABLE_ROOT  tip=$(git rev-parse --short HEAD)  kit=$(basename $KD)  out=$OUT"
K=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit; LT=tools/decomp_pipeline/linux_lane/lane_tools; O=rebuild/oracles/datum_witnesses.tsv
[ -z "$(git status --porcelain -- tools rebuild)" ] || { echo "worktree not clean"; echo P4B_TOOLS_DW_TEST_FAIL; exit 1; }
fail=0; ok() { echo "PASS  $*"; }; bad() { echo "FAIL  $*"; fail=1; }
for p in "$HERE"/patches/*.patch; do git apply --check "$p" && git apply "$p" && echo "applied $(basename $p)" || { bad "apply $p"; echo P4B_TOOLS_DW_TEST_FAIL; exit 1; }; done
trap 'cd "$WT"; git reset -q --hard; git clean -fdq -- rebuild tools; echo "tree reset, patches reversed"' EXIT
python3 -c "import ast;ast.parse(open('$K/datum_witness.py').read())" && bash -n $K/land_check.sh && ok "datum_witness.py parses; land_check.sh parses" || bad "syntax"
# ordering: step 4w runs after step 4 (objects) and step 3 (tables), and before step 8 (the tracker) and 8b (T3_ADD)
n3=$(grep -n '^step 3$' $K/land_check.sh | cut -d: -f1); n4=$(grep -n '^step 4$' $K/land_check.sh | cut -d: -f1); nw=$(grep -n '^step 4w$' $K/land_check.sh | cut -d: -f1); n8=$(grep -n '^step 8$' $K/land_check.sh | cut -d: -f1)
[ -n "$nw" ] && [ "$n3" -lt "$nw" ] && [ "$n4" -lt "$nw" ] && [ "$nw" -lt "$n8" ] && ok "step 4w sits after steps 3 and 4 and before step 8 (lines $n3 < $n4 < $nw < $n8)" || bad "step order"
# the landing path: land_followon.sh runs the kit's land_check.sh (this script) in the shared tree, then fin.sh, which commits rebuild/; a stop
# restores rebuild/oracles. So what step 4w writes is what lands, like TABLE_CHANGES and T3_ADD (no landing-script change is needed).
F=$LT/coordinator/c32/land_followon.sh; FN=$LT/coordinator/c32/fin.sh
grep -q 'bash $N/land_check.sh $L' $F && grep -q 'bash $C/fin.sh' $F && grep -q '^TOUCH=.*rebuild/oracles' $F && grep -q 'git add -A rebuild' $FN \
  && ok "landing path: land_followon runs land_check.sh in the tree then fin.sh (git add -A rebuild); TOUCH restores rebuild/oracles on a stop" || bad "landing path"
# fixture: the kit's files and table changes in the tree, the owners compiled where step 4 leaves them
while IFS=$'\t' read -r p sha n loc kind old; do [ "$p" = staged_path ] && continue; cp "$KD/stage/$p" "$p"; done < $KD/FILES.tsv
mkdir -p $OUT/run; awk -F'\t' 'NR>1{print $1}' $KD/OWNERS.tsv > $OUT/run/rows.txt
plan() { grep -A3 "Address = '$1'" rebuild/build_candidates.ps1 | grep '  Source' | sed "s/.*= '//;s/'.*//"; }
for a in $(cat $OUT/run/rows.txt); do mkdir -p $OUT/run/lv/${a:0:2}/${a:2:2}/$a; python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$(plan $a) $OUT/run/lv/${a:0:2}/${a:2:2}/$a/$a.obj > /dev/null 2>&1 || bad "cc $a"; done
dw() { python3 $K/datum_witness.py "$1" $OUT/run > $OUT/$2.log 2>&1; echo $?; }
mk() { rm -rf $OUT/k_$1; cp -r $KD $OUT/k_$1; }   # a broken copy of the kit
h0=$(git hash-object $O)
# 1. the stand-in datum spelling is still in the table (TABLE_CHANGES not applied yet): the table's name at the target is not the symbol, stop
rc=$(dw $KD pre_table); [ "$rc" = 1 ] && grep -q 'reloc_bindings at the target spells' $OUT/pre_table.log && [ "$(git hash-object $O)" = "$h0" ] && ok "1 before TABLE_CHANGES: stop (the stand-in spelling still names the datum); oracle untouched" || bad "1 (rc=$rc)"
python3 $LT/naming_batch/apply_table.py $KD/TABLE_CHANGES.tsv > $OUT/apply_table.log 2>&1 && grep -q 'misses 0' $OUT/apply_table.log || bad "apply_table"
# 2. the real lines: measured and added
n=$(grep -vc '^row' $KD/DATUM_WITNESSES.tsv); rc=$(dw $KD real)
[ "$rc" = 0 ] && [ "$(grep -c 'added$' $OUT/run/DATUM_WITNESS.txt)" = "$n" ] && [ "$(git diff -U0 -- $O | grep -c '^+0')" = "$n" ] && [ "$(git diff -U0 -- $O | grep -c '^-[^-]')" = 0 ] \
  && ok "2 the kit's $n lines: measured (thin row + hash, _\$E2 relocation to the datum, table name) and added; nothing removed" || bad "2 (rc=$rc)"
cp $O $OUT/oracle_after.tsv
# 3. idempotent: the same lines again are present, not added twice
rc=$(dw $KD again); [ "$rc" = 0 ] && cmp -s $O $OUT/oracle_after.tsv && grep -q "0 added, 0 refreshed, $n already present" $OUT/again.log && ok "3 rerun: $n already present, the oracle unchanged" || bad "3 (rc=$rc)"
git checkout -q -- $O
# 4. a wrong row_sha1
mk sha; awk -F'\t' -v OFS='\t' 'NR==2{$4="0000000000000000000000000000000000000000"} {print}' $KD/DATUM_WITNESSES.tsv > $OUT/k_sha/DATUM_WITNESSES.tsv
rc=$(dw $OUT/k_sha sha); [ "$rc" = 1 ] && grep -q 'row_sha1 000000000000 != recomputed' $OUT/sha.log && [ "$(git hash-object $O)" = "$h0" ] && ok "4 a wrong row_sha1: stop, oracle untouched" || bad "4 (rc=$rc)"
# 5. a wrong datum_target (the next datum's address): the relocation resolves elsewhere and the table names another symbol there
mk tgt; awk -F'\t' -v OFS='\t' 'NR==2{t=$2} NR==3{$2=t} NR!=2{print}' $KD/DATUM_WITNESSES.tsv > $OUT/k_tgt/DATUM_WITNESSES.tsv
rc=$(dw $OUT/k_tgt tgt); [ "$rc" = 1 ] && grep -q '_\$E2 relocation resolves to' $OUT/tgt.log && ok "5 a wrong datum_target: stop (the _\$E2 relocation resolves to the real datum)" || bad "5 (rc=$rc)"
# 6. not a thin row: without its OPTION_S line the row is not accepted
mk opt; head -1 $KD/OPTION_S.tsv > $OUT/k_opt/OPTION_S.tsv
rc=$(dw $OUT/k_opt opt); [ "$rc" = 1 ] && grep -q 'no OPTION_S.tsv line' $OUT/opt.log && ok "6 no OPTION_S line: stop" || bad "6 (rc=$rc)"
# 7. not a kit row: a line for a row outside OUT/rows.txt
mk row; cp $OUT/run/rows.txt $OUT/rows_keep.txt; grep -v "^$(awk -F'\t' 'NR==2{print $1}' $KD/DATUM_WITNESSES.tsv)$" $OUT/rows_keep.txt > $OUT/run/rows.txt
rc=$(dw $KD row); cp $OUT/rows_keep.txt $OUT/run/rows.txt; [ "$rc" = 1 ] && grep -q 'not a kit row or owner' $OUT/row.log && ok "7 a row that is not a kit row: stop" || bad "7 (rc=$rc)"
# 8. add-only: a "refresh" of an existing oracle line whose row the kit does not change stops; a symbol change of an existing line stops
L1=$(awk -F'\t' 'NR==2' $O); r1=$(echo "$L1" | cut -f1); mk ref; { head -1 $KD/DATUM_WITNESSES.tsv; echo "$L1" | awk -F'\t' -v OFS='\t' '{$4="1111111111111111111111111111111111111111"; print}'; } > $OUT/k_ref/DATUM_WITNESSES.tsv
echo "$r1" >> $OUT/run/rows.txt; rc=$(dw $OUT/k_ref ref); cp $OUT/rows_keep.txt $OUT/run/rows.txt
[ "$rc" = 1 ] && grep -q "refresh of a line whose row" $OUT/run/DATUM_WITNESS.txt && [ "$(git hash-object $O)" = "$h0" ] && ok "8 an existing oracle line (row 0x$r1, not changed by the kit) cannot be rewritten: stop, oracle untouched" || bad "8 (rc=$rc)"
# 9. a duplicate line in the kit
mk dup; { cat $KD/DATUM_WITNESSES.tsv; awk 'NR==2' $KD/DATUM_WITNESSES.tsv; } > $OUT/k_dup/DATUM_WITNESSES.tsv
rc=$(dw $OUT/k_dup dup); [ "$rc" = 1 ] && grep -q 'duplicate line in the kit' $OUT/dup.log && ok "9 a duplicate kit line: stop" || bad "9 (rc=$rc)"
# 10. a kit with no DATUM_WITNESSES.tsv is a no-op
mk none; rm $OUT/k_none/DATUM_WITNESSES.tsv; rc=$(dw $OUT/k_none none); [ "$rc" = 0 ] && grep -q 'datum witnesses: none' $OUT/none.log && [ "$(git hash-object $O)" = "$h0" ] && ok "10 no DATUM_WITNESSES.tsv: no-op" || bad "10 (rc=$rc)"
for n in pre_table real again sha tgt opt row ref dup none; do echo "--- $n"; head -4 $OUT/$n.log | cut -c1-240; done
[ $fail = 0 ] && echo P4B_TOOLS_DW_TEST_PASS || echo P4B_TOOLS_DW_TEST_FAIL
