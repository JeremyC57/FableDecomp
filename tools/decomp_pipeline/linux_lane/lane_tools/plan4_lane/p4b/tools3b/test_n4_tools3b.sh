#!/bin/bash
# test_n4_tools3b.sh WT [OUT] : N4_TOOLS3b's test at the tip (N4_TOOLS3 patch 01 applied there: orphan_check --symbols). WT is a clean
# worktree; the patch is applied, tested and reversed, and any fixture edit to the tree is put back. strongdef_check runs standalone with
# --selves (the retro form; the home object is compiled from the tree). Needs $S. Last line N4_TOOLS3B_TEST_PASS / _FAIL.
set -u -o pipefail
: "${S:?set S}"; WT=$(cd "$1" && pwd); HERE=$(cd "$(dirname "$0")" && pwd); OUT=${2:-$(mktemp -d)}; rm -rf "$OUT"; mkdir -p "$OUT"
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$WT W=$WT ORPHAN_JOBS=2 PYTHONDONTWRITEBYTECODE=1 CENSUS_CACHE=$S/census/cache
cd "$WT"; echo "FABLE_ROOT=$FABLE_ROOT  tip=$(git rev-parse --short HEAD)  out=$OUT"
K=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit; SD=$K/strongdef_check.py
[ -z "$(git status --porcelain -- tools rebuild)" ] || { echo "worktree not clean"; echo N4_TOOLS3B_TEST_FAIL; exit 1; }
grep -q -- "--symbols" $K/orphan_check.py || { echo "orphan_check.py has no --symbols (apply N4_TOOLS3 patch 01 first)"; echo N4_TOOLS3B_TEST_FAIL; exit 1; }
fail=0; ok() { echo "PASS  $*"; }; bad() { echo "FAIL  $*"; fail=1; }
X=rebuild/src/compiled/$(grep -A3 "Address = '008bbf90'" rebuild/build_candidates.ps1 | grep "  Source" | sed "s/.*= '//;s/'.*//")
for p in "$HERE"/patches/*.patch; do git apply --check "$p" && git apply "$p" && echo "applied $(basename $p)" || { bad "apply $p"; echo N4_TOOLS3B_TEST_FAIL; exit 1; }; done
trap 'cd "$WT"; git checkout -q -- "$X" 2>/dev/null; for p in $(ls -r "$HERE"/patches/*.patch); do git apply -R "$p"; done; echo "patches reversed"' EXIT
python3 -c "import ast;ast.parse(open('$SD').read())" && ok "strongdef_check parses" || bad "syntax"
kit() { mkdir -p $OUT/$1/kit $OUT/$1/out; printf 'staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n' > $OUT/$1/kit/FILES.tsv; printf 'address\tleaf\n' > $OUT/$1/kit/OWNERS.tsv; }
sd() { local n=$1; shift; nice -n 10 python3 $SD $OUT/$n/kit $OUT/$n/out --selves $OUT/$n/selves.txt "$@" > $OUT/$n.log 2>&1; echo $?; }

# 1. N1_MZB's self: every census definer is an IDENTICAL copy, nothing listed, no stop
kit mzb; printf '008fdf0f\t??1CAIStateGroup_MazeBase@@UAE@XZ\n' > $OUT/mzb/selves.txt; rc=$(sd mzb)
n=$(grep -c '^SAME' $OUT/mzb/out/STRONGDEF.txt); m=$(for a in 009026E7 0090270B 0090272F 00902753 00902777 0090279B 009027BF 00902E01; do grep -q "^SAME.* v 0x$a " $OUT/mzb/out/STRONGDEF.txt && echo $a; done | wc -l)
[ "$rc" = 0 ] && [ "$m" = 8 ] && ! grep -q '^OUTSIDE' $OUT/mzb/out/STRONGDEF.txt && ok "1 N1_MZB self: $n IDENTICAL (the 8 Maze parents among them), none listed, pass" || bad "1 (rc=$rc, $m of 8)"
# 2. a pre-existing DIFFERENT outside copy is listed, not stopped: 0x008BDF40's ??_G and 0x008BBF90's copy (class-model shape, alias-reached)
kit pre; printf '008bdf40\t??_GCCreatureAction_CastWillGhostSwordSpell@@UAEPAXI@Z\n' > $OUT/pre/selves.txt; rc=$(sd pre)
[ "$rc" = 0 ] && grep -q '^OUTSIDE.* v 0x008BBF90 .*pre-existing, listed; reached by alias' $OUT/pre/out/OUTSIDE_COPIES.txt && ok "2 pre-existing outside copy 0x008BBF90: listed (reached by alias), pass" || bad "2 (rc=$rc)"
# 3. the same with the kit changing that outside object (synthetic route: a staged replace of 0x008BBF90's source with a size pragma;
#    a real route reaches the comparison only through a fold row or a header 4b lets through): HEAD compiled from OUT/.../head_tree, stop
kit chg; cp $OUT/pre/selves.txt $OUT/chg/selves.txt; mkdir -p $OUT/chg/kit/stage/$(dirname $X)
{ printf '#pragma optimize("s", on)\n'; cat $X; } > $OUT/chg/kit/stage/$X
printf '%s\t%s\t%s\t%s\treplace\t%s\n' $X $(sha1sum $OUT/chg/kit/stage/$X | cut -c1-40) $(wc -l < $OUT/chg/kit/stage/$X) $OUT/chg/kit/stage/$X $(sha1sum $X | cut -c1-40) >> $OUT/chg/kit/FILES.tsv
h0=$(git hash-object $X); cp $OUT/chg/kit/stage/$X $X; rc=$(sd chg); git checkout -q -- $X
[ "$rc" = 1 ] && grep -q '^CLASH.* v 0x008BBF90 .*the kit changes an outside copy' $OUT/chg/out/STRONGDEF.txt && [ -d $OUT/chg/out/head_tree/rebuild/include ] \
  && [ "$(git hash-object $X)" = "$h0" ] && ok "3 the kit changes the outside copy: stop; HEAD side from a temp copy; tree untouched by the check" || bad "3 (rc=$rc)"
# 4. control: STRONGDEF_NO_DEFINERS=1 reads no census definer, so 0x008BBF90 is not read at all
kit ctl; cp $OUT/pre/selves.txt $OUT/ctl/selves.txt; rc=$(STRONGDEF_NO_DEFINERS=1 sd ctl)
[ "$rc" = 0 ] && ! grep -q '0x008BBF90' $OUT/ctl/out/STRONGDEF.txt && ok "4 control: without the census 0x008BBF90 is never read" || bad "4 (rc=$rc)"
for n in mzb pre chg ctl; do echo "--- $n"; grep -E 'new-self|definers' $OUT/$n.log | cut -c1-260; grep -E '0x008BBF90' $OUT/$n/out/STRONGDEF.txt | cut -c1-300; done
[ $fail = 0 ] && echo N4_TOOLS3B_TEST_PASS || echo N4_TOOLS3B_TEST_FAIL
