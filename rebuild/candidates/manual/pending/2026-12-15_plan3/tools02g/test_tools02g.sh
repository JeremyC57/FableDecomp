#!/bin/bash
# tools02g test: 6b's selection-change check (patch 01) on the S2_SELFIX homes, then TEST_TOOLS02G_OK.
#   test_tools02g.sh WT [OUT]
#     WT   a worktree of this repo with nothing changed under rebuild/ or tools/ (checked out detached at 91e8ee42be, the S2_SELFIX landing,
#          and left at the tip it was found at; never the shared checkout).
#     OUT  scratch output dir (default $S/names3/tools02g_test; wiped)
# Lane env: S set, the wine env (sourced here), the census cache $S/census/cache (read only).
# Case: the S2_SELFIX homes 0x008C33E0 (GetSubDef<CJackOfBladesBattleDef>), 0x008CBFF0 (<CSummonerDef>) and 0x008E3240
# (<CThunderBattleDef>). Their HEAD objects are compiled from the text before S2_SELFIX (91e8ee42be^: the instance NODUPLICATES), their
# new objects from the S2_SELFIX text (pick-any), in the 91e8ee42be tree, whose callers still emit their own copies. The tools are the
# tip's coordinator/kit/strongdef_check.py (with and without the patch), comdat_cmp.py, objeq_rename.py and shared_gates.py, copied out
# so they run in that older tree. Unpatched: exit 0 and no line names a caller (the selection change is not read). Patched: exit 1, and
# CLASH `selection 1 -> 2` lines against the seven DIFFERENT callers N2's cause table lists for these homes (0x008C12D0, 0x008C1600,
# 0x008C2550, 0x00973DC0, 0x008CB250, 0x008DD7E0, 0x00909070; $S/rows9/sub/DIFF_CAUSES.tsv).
set -o pipefail
: "${S:?set S}"; WT=$(cd "${1:?worktree}" && pwd); OUT=${2:-$S/names3/tools02g_test}
N=$(cd "$(dirname "$0")" && pwd); AT=91e8ee42be
[ "$(realpath "$WT")" != /home/user/FableDecomp ] || { echo "WT must be a separate worktree"; exit 2; }
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$WT W=$WT S PYTHONDONTWRITEBYTECODE=1
cd "$WT" || exit 2
[ -z "$(git status --porcelain -- rebuild tools)" ] || { echo "worktree has changes under rebuild/ or tools/"; exit 2; }
TIP=$(git rev-parse HEAD); rm -rf "$OUT"; mkdir -p "$OUT"; fails=0
trap 'cd "$WT"; git checkout -q -- . 2>/dev/null; git checkout -q --detach '$TIP EXIT
ck() { if eval "$2"; then echo "ok   $1"; else echo "FAIL $1"; fails=$((fails+1)); fi; }
CO=tools/decomp_pipeline/linux_lane/lane_tools/coordinator
for v in unpatched patched; do mkdir -p $OUT/tools_$v/coordinator/kit; cp $CO/objeq_rename.py $CO/shared_gates.py $OUT/tools_$v/coordinator/; cp $CO/kit/comdat_cmp.py $CO/kit/strongdef_check.py $OUT/tools_$v/coordinator/kit/; done
(cd $OUT/tools_patched && patch -s -p5 < $N/patches/01_strongdef_selection_change.patch) || { echo "FAIL patch 01 does not apply to the tip's strongdef_check.py"; exit 1; }
git checkout -q --detach $AT || exit 2
src() { python3 - "$1" <<'PY'
import re, sys
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", b))
    if kv.get('Address', '').lower() == sys.argv[1]: print(kv['Source'], *[f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')])
PY
}
ROWS="008c33e0 008cbff0 008e3240"
for a in $ROWS; do f=($(src $a)); p=rebuild/src/compiled/${f[0]}
  mkdir -p $OUT/r/lv/${a:0:2}/${a:2:2}/$a $OUT/r/own_head
  python3 -I $CO/../c32x/fx/cc.py $p $OUT/r/lv/${a:0:2}/${a:2:2}/$a/$a.obj "${f[@]:1}" >/dev/null 2>&1 || { echo "FAIL compile $a (S2_SELFIX text)"; exit 1; }
  git show $AT^:$p > $p; python3 -I $CO/../c32x/fx/cc.py $p $OUT/r/own_head/$a.obj "${f[@]:1}" >/dev/null 2>&1 || { echo "FAIL compile $a (pre-S2_SELFIX text)"; exit 1; }
  git checkout -q -- $p; done
mkdir -p $OUT/kit; printf 'staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n' > $OUT/kit/FILES.tsv
for v in unpatched patched; do rm -rf $OUT/$v; mkdir -p $OUT/$v; cp -a $OUT/r/lv $OUT/r/own_head $OUT/$v/
  CENSUS_CACHE=$S/census/cache python3 $OUT/tools_$v/coordinator/kit/strongdef_check.py $OUT/kit $OUT/$v $ROWS > $OUT/$v.log 2>&1; echo $? > $OUT/$v.rc; done
ck "setup: each home's HEAD object defines its instance NODUPLICATES and its new object pick-any" "grep -q . $OUT/unpatched.log"
ck "unpatched: exit 0, no line names a caller" "[ \$(cat $OUT/unpatched.rc) = 0 ] && ! grep -qE '0x(008C12D0|008C1600|008C2550|00973DC0|008CB250|008DD7E0|00909070)' $OUT/unpatched/STRONGDEF.txt"
ck "patched: exit 1, 3 selection changes read" "[ \$(cat $OUT/patched.rc) = 1 ] && grep -q 'selection-change check (tools02g): 3 symbols' $OUT/patched.log"
for c in 008C12D0 008C1600 008C2550 00973DC0 008CB250 008DD7E0 00909070; do
  ck "patched: CLASH selection 1 -> 2 against the DIFFERENT caller 0x$c" "grep -qP '^CLASH\t0x008(C33E0|CBFF0|E3240) selection 1 -> 2 \(pickany\) v 0x$c \(pickany\).*comdat_cmp DIFFERENT' $OUT/patched/STRONGDEF.txt"; done
echo "failures: $fails"
[ $fails = 0 ] && echo TEST_TOOLS02G_OK
