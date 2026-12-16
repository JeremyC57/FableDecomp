#!/bin/bash
# test_n4_tools2.sh WT [OUT] : N4_TOOLS2's test. WT is a clean worktree at the tip; the patches are applied to it, tested and reversed.
# Fixture kits are generated into OUT from the tree's own landed files (no retail bytes) and fed to kit/include_gate.py; the last line is
# N4_TOOLS2_TEST_PASS or N4_TOOLS2_TEST_FAIL. Read-only on the tree apart from the patch, which is reversed at the end.
set -u -o pipefail
WT=$(cd "$1" && pwd); HERE=$(cd "$(dirname "$0")" && pwd); OUT=${2:-$(mktemp -d)}; rm -rf "$OUT"; mkdir -p "$OUT"
cd "$WT"; echo "FABLE_ROOT=$WT  tip=$(git rev-parse --short HEAD)  out=$OUT"
LC=tools/decomp_pipeline/linux_lane/lane_tools/coordinator; IG=$LC/kit/include_gate.py; LCK=$LC/kit/land_check.sh
[ -z "$(git status --porcelain -- tools rebuild/src rebuild/tests)" ] || { echo "worktree not clean"; echo N4_TOOLS2_TEST_FAIL; exit 1; }
fail=0; ok() { echo "PASS  $*"; }; bad() { echo "FAIL  $*"; fail=1; }
for p in "$HERE"/patches/*.patch; do git apply --check "$p" && git apply "$p" && echo "applied $(basename $p)" || { bad "apply $p"; echo N4_TOOLS2_TEST_FAIL; exit 1; }; done
trap 'cd "$WT"; for p in $(ls -r "$HERE"/patches/*.patch); do git apply -R "$p"; done; echo "patches reversed"' EXIT
bash -n $LCK && ok "land_check.sh parses" || bad "land_check.sh syntax"
grep -q 'kit/include_gate.py --root . $NR' $LCK && ok "step 1 calls include_gate.py" || bad "hook missing"

# fixtures: P = 0x0069F2B0's source, which five landed thin rows include in exact case (0x006A0730, 0x0069EE90, 0x0069EEB0,
# 0x0069EEC0, 0x0069EED0); D = the portable driver of 0x00497890 (no catalog row)
P=rebuild/src/compiled/00/69/CCreatureActionUseObject_FinishAction_0069f2b0.cpp
PC=rebuild/src/compiled/00/69/CCreatureActionUseObject_FinishAction_0069F2B0.cpp      # the case rename
I=rebuild/src/compiled/00/6a/CTCParamsPhysicsBase_scalardeletingdestructor_006a0730.cpp
G=rebuild/src/compiled/00/49/global_GFROR13_00497890.cpp; GC=rebuild/src/compiled/00/49/global_GFROR13_00497890X.cpp
INCS="006a0730 0069ee90 0069eeb0 0069eec0 0069eed0"
mk() {   # mk NAME : an empty kit folder
  K=$OUT/$1; mkdir -p $K/stage; printf 'staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n' > $K/FILES.tsv
  printf 'address\tleaf\n' > $K/OWNERS.tsv; : > $K/ROWS.txt; }
stage() {   # stage KIND PATH [TEXTFILE] : a FILES.tsv line, with the staged text (default: the tree's text of PATH)
  local kind=$1 p=$2 t=${3:-$2} h=-; mkdir -p $K/stage/$(dirname $p); cp $t $K/stage/$p
  [ -f $p ] && h=$(sha1sum $p | cut -c1-40)
  printf '%s\t%s\t%s\t%s\t%s\t%s\n' $p $(sha1sum $K/stage/$p | cut -c1-40) $(wc -l < $K/stage/$p) $NR/stage/$p $kind $([ $kind = add ] && echo - || echo $h) >> $K/FILES.tsv; }
del() { printf '%s\t-\t-\t-\tdelete\t%s\n' $1 $(sha1sum $1 | cut -c1-40) >> $K/FILES.tsv; }
own() { for a in "$@"; do printf '%s\t-\n' $a >> $K/OWNERS.tsv; done; }
run() { python3 -I $IG --root . $OUT/$1 > $OUT/$1.log 2>&1; echo $?; }
[ -f $P ] && [ -f $I ] && [ -f $G ] || { bad "fixture files missing at this tip"; echo N4_TOOLS2_TEST_FAIL; exit 1; }

# A. a case-only rename (add P', delete P) with no includer carried: stops, and names all five includers
mk A; NR=$OUT/A; stage add $PC $P; del $P
rc=$(run A); n=$(for a in $INCS; do grep -qP "^  $a " $OUT/A.log && echo $a; done | wc -l)
[ "$rc" = 1 ] && [ "$n" = 5 ] && grep -q '^includer stop: 5 ' $OUT/A.log && ok "A rename by case: stop names the 5 includers" || bad "A (rc=$rc named=$n)"
# B. the same rename with the five includers carried as owners: passes the includer stop (their includes still name P in lower case,
#    so the exact-case check then stops on the owners' text: an owner is only clean once its include is respelt)
mk B; NR=$OUT/B; stage add $PC $P; del $P; own 0069f2b0 $INCS
rc=$(run B); [ "$rc" = 1 ] && ! grep -q '^includer stop' $OUT/B.log && [ "$(grep -c '^include case mismatch' $OUT/B.log)" = 5 ] \
  && ok "B owners carried: no includer stop; the 5 stale lowercase includes stop the exact-case check" || bad "B (rc=$rc)"
# B2. B with the five includers' includes respelt to P' (staged replace): passes
mk B2; NR=$OUT/B2; stage add $PC $P; del $P; own 0069f2b0 $INCS
for f in $(grep -rl --include='*.cpp' "$(basename $P)" rebuild/src rebuild/tests | grep -vxF $P); do
  sed "s#$(basename $P)#$(basename $PC)#" $f > $OUT/B2_$(basename $f); stage replace $f $OUT/B2_$(basename $f); done
rc=$(run B2); [ "$rc" = 0 ] && ok "B2 owners carried and respelt: pass" || { bad "B2 (rc=$rc)"; cat $OUT/B2.log | head; }
# C. a same-path replace of P whose row is an owner: the five exact-case includers are regraded by step 4 (--with-includers): pass
mk C; NR=$OUT/C; { cat $P; echo '// fixture edit'; } > $OUT/C.cpp; stage replace $P $OUT/C.cpp; own 0069f2b0
rc=$(run C); [ "$rc" = 0 ] && [ "$(grep -cP '\tcarried' $OUT/C.log)" = 5 ] && ok "C replace, row an owner: the 5 includers carried by step 4" || { bad "C (rc=$rc)"; head $OUT/C.log; }
# C2. the same replace with P's row not in the kit: step 4 does not regrade the includers: stop
mk C2; NR=$OUT/C2; stage replace $P $OUT/C.cpp
rc=$(run C2); [ "$rc" = 1 ] && grep -q '^includer stop: 5 ' $OUT/C2.log && ok "C2 replace, row not in the kit: stop" || bad "C2 (rc=$rc)"
# C3. a same-path replace reached by a non-owner through a case-changed include: step 4's exact-case search misses it, so it stops
mk C3; NR=$OUT/C3; stage replace $P $OUT/C.cpp; own 0069f2b0; sed "s#$(basename $P)#$(basename $PC)#" $I > $OUT/C3_i.cpp
cp $I $OUT/C3_keep.cpp; cp $OUT/C3_i.cpp $I         # the tree holds a landed row with a case-changed include (the tip's 0x0090010E shape)
rc=$(run C3); cp $OUT/C3_keep.cpp $I
[ "$rc" = 1 ] && grep -q '^includer stop: 1 ' $OUT/C3.log && grep -qP '^  006a0730 ' $OUT/C3.log \
  && ok "C3 replace reached through a case-changed include of a non-owner: stop on 0x006A0730" || bad "C3 (rc=$rc)"
# D. the exact-case check alone: an owner's include respelt in lower case stops
mk D; NR=$OUT/D; sed 's#CCreatureActionUseObject_FinishAction_0069f2b0#ccreatureactionuseobject_finishaction_0069f2b0#' $I > $OUT/D.cpp; stage replace $I $OUT/D.cpp; own 006a0730
rc=$(run D); [ "$rc" = 1 ] && grep -q '^include case mismatch: '$I $OUT/D.log && ok "D exact-case: lowercase include stops" || bad "D (rc=$rc)"
# E. case collision: add P' and keep P
mk E; NR=$OUT/E; stage add $PC $P
rc=$(run E); [ "$rc" = 1 ] && grep -q '^case collision' $OUT/E.log && ok "E case collision stops" || bad "E (rc=$rc)"
# F. a row with no catalog address (the portable driver of 0x00497890) includes a renamed source: stops, includer `-`
mk F; NR=$OUT/F; stage add $GC $G; del $G; own 00497890
rc=$(run F); [ "$rc" = 1 ] && grep -qP '^  - rebuild/tests/portable/rows/00497890_GFROR13_driver.cpp' $OUT/F.log && ok "F portable driver (no row) stops" || bad "F (rc=$rc)"
# G. an add-only kit touches nothing: pass
mk G; NR=$OUT/G; echo '// fixture' > $OUT/G.cpp; stage add rebuild/src/compiled/00/69/zz_fixture_0069ffff.cpp $OUT/G.cpp
rc=$(run G); [ "$rc" = 0 ] && ok "G add only: pass" || bad "G (rc=$rc)"
# H. the tip's two stale includes (until N1_E1FIX lands): a kit carrying 0x0090010E as an owner without respelling it stops
if grep -q 'scalardeletingdestructor_009000f2' rebuild/src/compiled/00/90/*_0090010e.cpp 2>/dev/null; then
  mk H; NR=$OUT/H; own 0090010e; rc=$(run H)
  [ "$rc" = 1 ] && grep -q '^include case mismatch' $OUT/H.log && ok "H tip 0x0090010E as an unfixed owner stops" || bad "H (rc=$rc)"
else echo "skip  H (the tip's 0x0090010E include is fixed)"; fi
# control: the unpatched includer search (naming_status.includers_of, exact case, step 4's) does not see P' -> P includers
python3 - "$PC" "$P" <<'PY' > $OUT/control.log 2>&1
import sys; sys.path.insert(0, 'tools/decomp_pipeline'); import naming_status as ns
pc, p = (x.split('rebuild/src/compiled/')[1] for x in sys.argv[1:3]); lr = ns.landed_rows()
print(len(ns.includers_of(pc, lr)), len(ns.includers_of(p, lr)))
PY
[ "$(cat $OUT/control.log)" = "0 5" ] && ok "control: step 4's exact-case search finds 0 includers of the case-renamed file (5 of the old)" || bad "control ($(cat $OUT/control.log))"
for k in A B B2 C C2 C3 D E F G H; do [ -f $OUT/$k.log ] && { echo "--- $k"; grep -v -P '\tcarried$' $OUT/$k.log | cut -c1-260 | head -12; }; done
[ $fail = 0 ] && echo N4_TOOLS2_TEST_PASS || echo N4_TOOLS2_TEST_FAIL
