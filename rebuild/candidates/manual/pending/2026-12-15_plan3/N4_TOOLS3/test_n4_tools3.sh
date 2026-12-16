#!/bin/bash
# test_n4_tools3.sh WT [OUT] : N4_TOOLS3's fast test at the tip (the long replays are in replay/). WT is a clean worktree; the patches are
# applied, tested and reversed. Needs $S (the lane root: wine env, shared orphan cache). Last line N4_TOOLS3_TEST_PASS / _FAIL.
set -u -o pipefail
: "${S:?set S}"; WT=$(cd "$1" && pwd); HERE=$(cd "$(dirname "$0")" && pwd); OUT=${2:-$(mktemp -d)}; rm -rf "$OUT"; mkdir -p "$OUT"
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$WT W=$WT ORPHAN_JOBS=2 PYTHONDONTWRITEBYTECODE=1
cd "$WT"; echo "FABLE_ROOT=$FABLE_ROOT  tip=$(git rev-parse --short HEAD)  out=$OUT"
K=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit
[ -z "$(git status --porcelain -- tools rebuild)" ] || { echo "worktree not clean"; echo N4_TOOLS3_TEST_FAIL; exit 1; }
fail=0; ok() { echo "PASS  $*"; }; bad() { echo "FAIL  $*"; fail=1; }
for p in "$HERE"/patches/*.patch; do git apply --check "$p" && git apply "$p" && echo "applied $(basename $p)" || { bad "apply $p"; echo N4_TOOLS3_TEST_FAIL; exit 1; }; done
trap 'cd "$WT"; for p in $(ls -r "$HERE"/patches/*.patch); do git apply -R "$p"; done; echo "patches reversed"' EXIT
python3 -c "import ast;ast.parse(open('$K/orphan_check.py').read());ast.parse(open('$K/strongdef_check.py').read())" && ok "both helpers parse" || bad "syntax"
mkdir -p $OUT/kit; git show HEAD:rebuild/oracles/self_symbols.tsv > $OUT/hs.tsv; git show HEAD:rebuild/oracles/reloc_bindings.tsv > $OUT/hb.tsv

# 1. --symbols: the definer census of ??1CAIStateGroup_MazeBase@@UAE@XZ lists the 8 Maze parents (N1_MZB's 6b read none of them)
echo '??1CAIStateGroup_MazeBase@@UAE@XZ' > $OUT/mzb.txt
nice -n 10 python3 $K/orphan_check.py --symbols $OUT/mzb.txt $OUT/kit $OUT/mzb - - > $OUT/mzb.log 2>&1; rc=$?
n=0; for a in 009026e7 0090270b 0090272f 00902753 00902777 0090279b 009027bf 00902e01; do grep -qP "^\?\?1CAIStateGroup_MazeBase@@UAE@XZ\t$a\tdefines\t" $OUT/mzb/ORPHANS.tsv && n=$((n+1)); done
[ $rc = 0 ] && [ $n = 8 ] && ok "1 --symbols: the 8 Maze parents define the N1_MZB self ($(grep -c defines $OUT/mzb/ORPHANS.tsv) definers in all)" || bad "1 (rc=$rc, $n of 8)"

# 2. live self: a HEAD self line for a symbol that the tree's tables lack but a landed row's Leaf line names is not censused
python3 - $OUT/hs.tsv > $OUT/live_pick.txt <<'PY'
import sys, re; sys.path.insert(0, 'tools/decomp_pipeline'); import naming_status as ns
have = set()
for l in open(sys.argv[1]).read().splitlines()[1:]:
    q = l.split('\t'); have.add(q[1] if len(q) > 1 else '')
for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]: have.add(l.split('\t')[0])
for a, kv in sorted(ns.landed_rows().items()):
    lf = ns.leaf_of(kv['Source'])
    if lf.startswith('?') and ns.complete(lf) and not lf.startswith('??_') and lf not in have and '?A0x' not in lf:
        print(a, lf, sep='\t'); break
PY
read A SY < $OUT/live_pick.txt
{ cat $OUT/hs.tsv; printf '%s\t%s\tRELOCATION_MATCH\t\n' 00000001 "$SY"; } > $OUT/hs_live.tsv
python3 $K/orphan_check.py $OUT/kit $OUT/live $OUT/hs_live.tsv $OUT/hb.tsv > $OUT/live.log 2>&1; rc=$?
[ $rc = 0 ] && grep -q '1 symbols leave the tables; 1 of them are still a landed row' $OUT/live.log && grep -q '0 symbols lose their last address' $OUT/live.log \
  && ok "2 live self: $SY (row 0x$A, no table line) keeps its address" || bad "2 (rc=$rc)"
# 3. control: a symbol no row names in its Leaf line still loses its last address (and is censused; no candidate names it)
{ cat $OUT/hs.tsv; printf '%s\t%s\tRELOCATION_MATCH\t\n' 00000001 '?NoSuchFunction@CN4NoSuchClass@@QAEXXZ'; } > $OUT/hs_none.tsv
python3 $K/orphan_check.py $OUT/kit $OUT/none $OUT/hs_none.tsv $OUT/hb.tsv > $OUT/none.log 2>&1; rc=$?
[ $rc = 0 ] && grep -q '1 symbols lose their last address' $OUT/none.log && ok "3 control: an unnamed symbol still loses its last address" || bad "3 (rc=$rc)"
# 4. 6b wiring: strongdef_check runs the census on its new selves unless STRONGDEF_NO_DEFINERS=1
grep -q "'--symbols', sf, kit, od" $K/strongdef_check.py && grep -q "STRONGDEF_NO_DEFINERS" $K/strongdef_check.py && ok "4 strongdef_check calls the definer census" || bad "4"
for f in mzb live none; do echo "--- $f"; grep -v '^  ' $OUT/$f.log | head -8; done
[ $fail = 0 ] && echo N4_TOOLS3_TEST_PASS || echo N4_TOOLS3_TEST_FAIL
