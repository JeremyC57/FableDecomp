#!/bin/bash
# tools02h test: lane writers take the cwd's checkout, never a FABLE_ROOT that names another checkout (V01-2), then TEST_TOOLS02H_OK.
#   test_tools02h.sh WT [OUT]
#     WT   a worktree of this repo with nothing changed under tools/ (never the shared checkout); its tip's tools are copied out
#     OUT  scratch output dir (default $S/names3/tools02h_test; wiped)
# Nothing here touches WT or the shared checkout: the cases run in two throwaway git checkouts made under OUT ("mine", the cwd, and
# "other", standing for the shared checkout env.sh names), plus one plain directory ("plain", no git, the tools02f D form).
# Cases (unpatched = the tip's tools, patched = with patches/01_write_root.patch):
#   A apply_table.py, cwd mine, FABLE_ROOT=other: unpatched writes other (the bug); patched exits 1 with the refusal, other and mine unchanged
#   B patched, FABLE_ROOT_FORCE=1: writes other (on purpose)
#   C patched, FABLE_ROOT unset: writes mine;  D patched, FABLE_ROOT=mine: writes mine;  E patched, FABLE_ROOT=plain: writes plain
#   F apply_rows.py, cwd mine, FABLE_ROOT=other: unpatched copies into other's landed file; patched refuses; patched FABLE_ROOT=mine copies into mine
#   G respell_batch.py main(), cwd mine, FABLE_ROOT=other: patched sets FABLE_ROOT and W to mine before prep / build run (prep stubbed),
#     unpatched leaves FABLE_ROOT=other; and verify_moves hands apply_table FABLE_ROOT=ROOT (source check)
set -o pipefail
: "${S:?set S}"; WT=$(cd "${1:?worktree}" && pwd); OUT=${2:-$S/names3/tools02h_test}
N=$(cd "$(dirname "$0")" && pwd)
[ "$(realpath "$WT")" != /home/user/FableDecomp ] || { echo "WT must be a separate worktree"; exit 2; }
[ -z "$(git -C "$WT" status --porcelain -- tools)" ] || { echo "worktree has changes under tools/"; exit 2; }
export PYTHONDONTWRITEBYTECODE=1; unset FABLE_ROOT_FORCE
rm -rf "$OUT"; mkdir -p "$OUT"; fails=0
ck() { if eval "$2"; then echo "ok   $1"; else echo "FAIL $1"; fails=$((fails+1)); fi; }
LT=tools/decomp_pipeline/linux_lane/lane_tools
for v in unpatched patched; do mkdir -p $OUT/tools_$v; (cd "$WT" && tar cf - $LT/lane_root.py $LT/naming_batch/apply_table.py $LT/naming_batch/apply_rows.py \
  $LT/naming_batch/respell_batch.py $LT/naming_batch/census_pairs.py 2>/dev/null) | (cd $OUT/tools_$v && tar xf -); done
(cd $OUT/tools_patched && patch -s -p1 < $N/patches/01_write_root.patch) || { echo "FAIL patch 01 does not apply to the tip's tools"; exit 1; }
mk() {  # a throwaway checkout: a two-line table, a catalog with one row, its landed source
  mkdir -p $1/rebuild/oracles $1/rebuild/src/compiled/00/40; printf 'symbol\ttarget\twitness\n?f@@YAXXZ\t00401000\t00402000\n' > $1/rebuild/oracles/reloc_bindings.tsv
  printf "\$x = @(\n    [pscustomobject]@{\n        Address = '00401000'\n        Source = '00/40/f_00401000.cpp'\n    }\n)\n" > $1/rebuild/build_candidates.ps1
  echo '// landed' > $1/rebuild/src/compiled/00/40/f_00401000.cpp
  if [ "$2" = git ]; then git -C $1 init -q && git -C $1 add -A && git -C $1 -c user.name=t -c user.email=t@t commit -qm init; fi; }
fresh() { rm -rf $OUT/mine $OUT/other $OUT/plain; mk $OUT/mine git; mk $OUT/other git; mk $OUT/plain; }
TC=$OUT/tc.tsv; printf 'action\tsymbol\ttarget\twitness\tnote\nadd\t?g@@YAXXZ\t00403000\t00404000\ttest\n' > $TC
has() { grep -qF '?g@@YAXXZ' $1/rebuild/oracles/reloc_bindings.tsv; }
at() { (cd $OUT/mine && env $1 python3 $OUT/tools_$2/$LT/naming_batch/apply_table.py $TC) > $OUT/$3.log 2>&1; echo $? > $OUT/$3.rc; }
echo "== A. apply_table, FABLE_ROOT = another checkout"
fresh; at FABLE_ROOT=$OUT/other unpatched A_unpatched
ck "A unpatched writes the other checkout (the bug)" "has $OUT/other && ! has $OUT/mine"
fresh; at FABLE_ROOT=$OUT/other patched A_patched
ck "A patched refuses (exit 1, refusal text)" "[ \$(cat $OUT/A_patched.rc) = 1 ] && grep -q 'is another checkout' $OUT/A_patched.log"
ck "A patched leaves both tables unchanged" "! has $OUT/other && ! has $OUT/mine"
echo "== B-E. apply_table, patched"
fresh; at "FABLE_ROOT=$OUT/other FABLE_ROOT_FORCE=1" patched B; ck "B FABLE_ROOT_FORCE=1 writes the other checkout" "has $OUT/other && ! has $OUT/mine"
fresh; (cd $OUT/mine && env -u FABLE_ROOT python3 $OUT/tools_patched/$LT/naming_batch/apply_table.py $TC) > $OUT/C.log 2>&1
ck "C FABLE_ROOT unset writes the cwd checkout" "has $OUT/mine && ! has $OUT/other"
fresh; at FABLE_ROOT=$OUT/mine patched D; ck "D FABLE_ROOT = the cwd checkout writes it" "has $OUT/mine && ! has $OUT/other"
fresh; at FABLE_ROOT=$OUT/plain patched E; ck "E FABLE_ROOT = a plain scratch tree writes it (the tools02f D form)" "has $OUT/plain && ! has $OUT/mine && ! has $OUT/other"
echo "== F. apply_rows"
mkdir -p $OUT/hb/rows; echo '// handed back' > $OUT/hb/rows/00401000.cpp
ar() { (cd $OUT/mine && env $1 python3 $OUT/tools_$2/$LT/naming_batch/apply_rows.py $OUT/hb/rows) > $OUT/$3.log 2>&1; echo $? > $OUT/$3.rc; }
got() { grep -q 'handed back' $1/rebuild/src/compiled/00/40/f_00401000.cpp; }
fresh; ar FABLE_ROOT=$OUT/other unpatched F_unpatched; ck "F unpatched copies into the other checkout (the bug)" "got $OUT/other && ! got $OUT/mine"
fresh; ar FABLE_ROOT=$OUT/other patched F_patched; ck "F patched refuses and copies nothing" "[ \$(cat $OUT/F_patched.rc) = 1 ] && ! got $OUT/other && ! got $OUT/mine"
fresh; ar FABLE_ROOT=$OUT/mine patched F_mine; ck "F patched, FABLE_ROOT = cwd checkout, copies into it" "got $OUT/mine && ! got $OUT/other"
echo "== G. respell_batch exports the worktree root"
rb() { (cd $OUT/mine && FABLE_ROOT=$OUT/other W=$OUT/other S=$OUT python3 - $OUT/tools_$1/$LT/naming_batch <<'PY'
import os, sys
sys.path.insert(0, sys.argv[1]); import respell_batch as R
R.prep = lambda a: print('FABLE_ROOT=%s W=%s' % (os.environ.get('FABLE_ROOT'), os.environ.get('W')))
sys.argv = ['respell_batch.py', 'prep', 'k.tsv', os.path.join(os.environ['S'], 'rb_out')]; R.main()
PY
) > $OUT/G_$1.log 2>&1; }
fresh; rb unpatched; rb patched; M=$(realpath $OUT/mine)
ck "G unpatched leaves FABLE_ROOT on the other checkout" "grep -q 'FABLE_ROOT=$OUT/other ' $OUT/G_unpatched.log"
ck "G patched sets FABLE_ROOT and W to the worktree" "grep -q 'FABLE_ROOT=$M W=$M' $OUT/G_patched.log"
ck "G patched verify_moves passes FABLE_ROOT=ROOT to apply_table" "grep -q \"apply_table.py'), tf\], env=dict(os.environ, FABLE_ROOT=ROOT))\" $OUT/tools_patched/$LT/naming_batch/respell_batch.py"
[ $fails -eq 0 ] && echo TEST_TOOLS02H_OK || { echo "TEST_TOOLS02H_FAILED $fails"; exit 1; }
