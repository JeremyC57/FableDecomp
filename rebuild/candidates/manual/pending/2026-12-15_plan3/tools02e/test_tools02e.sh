#!/bin/bash
# tools02e test, at 0d263e1f57: each patch against a replayed case, with and without it, then TEST_TOOLS02E_OK.
#   test_tools02e.sh WT [OUT]
#     WT   a worktree of this repo with nothing changed under rebuild/ or tools/ (checked out detached; never the shared checkout).
#          Patches the test applies are reverted at the end.
#     OUT  scratch output dir (default $S/names3/tools02e_test; wiped)
# Lane env: S set, the wine env (sourced here), FABLE_EXE (retail Fable.exe, from env.sh), the census cache $S/census/cache (read only).
#   A. patches/01 (vtgate2.py: a struct's RTTI type descriptor `.?AU`): S2_SPS's 0x008808E0 (CStackEntry) and 0x00884BC0 objects. Unpatched,
#      each reads two `retail vftable not found` lines and GATE2 BAD; patched, 0 such lines and GATE2 OK. A class (`.?AV`) control,
#      0x00447A40, keeps the same verdict.
#   B. patches/02 (strongdef_check.py --selves, the retro screen's two false readings):
#      B1 0x00C645D0's self against 0x00C67AE0, an Option S thin row of its unit: unpatched CLASH, patched no clash;
#      B2 0x00857250's anonymous-namespace self: unpatched NOCOPY (the ?A0x hash differs per compile), patched ANON.
set -o pipefail
: "${S:?set S}"; WT=$(cd "${1:?worktree}" && pwd); OUT=${2:-$S/names3/tools02e_test}
N=$(cd "$(dirname "$0")" && pwd)
[ "$(realpath "$WT")" != /home/user/FableDecomp ] || { echo "WT must be a separate worktree"; exit 2; }
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$WT W=$WT S
cd "$WT" || exit 2
[ -z "$(git status --porcelain -- rebuild tools)" ] || { echo "worktree has changes under rebuild/ or tools/"; exit 2; }
git checkout -q --detach 0d263e1f57 || exit 2
rm -rf "$OUT"; mkdir -p "$OUT"; fails=0; APPLIED=""
ck() { if eval "$2"; then echo "ok   $1"; else echo "FAIL $1"; fails=$((fails+1)); fi; }
cleanup() { cd "$WT"; for p in $APPLIED; do git apply -R $N/patches/$p 2>/dev/null; done; }
trap cleanup EXIT
pre() { if git apply --check -R $N/patches/$1 2>/dev/null; then echo "note: $1 is already applied; its control run is skipped"; return 1; fi; return 0; }
apply() { git apply $N/patches/$1 || { echo "FAIL $1 does not apply"; exit 1; }; APPLIED="$1 $APPLIED"; }
cc() { local f=($(python3 - "$1" <<'PY'
import re, sys
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", b))
    if kv.get('Address', '').lower() == sys.argv[1]: print(kv['Source'], *[f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')])
PY
)); mkdir -p $(dirname $2); python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py rebuild/src/compiled/${f[0]} $2 "${f[@]:1}" >/dev/null 2>&1; [ -f $2 ]; }
VT=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/vtgate2.py
SD=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/strongdef_check.py

echo "== A. vtgate2.py .?AU type descriptors (patch 01)"
A=$OUT/A; mkdir -p $A
for a in 008808e0 00884bc0 00447a40; do cc $a $A/$a.obj || { echo "FAIL compile $a"; exit 1; }; done
nf() { grep -c 'retail vftable not found' $1; }
if pre 01_vtgate2_struct_typedesc.patch; then
  for a in 008808e0 00884bc0 00447a40; do python3 $VT $A/$a.obj > $A/$a.unpatched.txt 2>&1; done
  ck "A unpatched: 0x008808E0 reads 2 'retail vftable not found' and GATE2 BAD" "[ \$(nf $A/008808e0.unpatched.txt) = 2 ] && tail -1 $A/008808e0.unpatched.txt | grep -q 'GATE2 BAD'"
  ck "A unpatched: 0x00884BC0 reads 2 'retail vftable not found' and GATE2 BAD" "[ \$(nf $A/00884bc0.unpatched.txt) = 2 ] && tail -1 $A/00884bc0.unpatched.txt | grep -q 'GATE2 BAD'"
  apply 01_vtgate2_struct_typedesc.patch
fi
for a in 008808e0 00884bc0 00447a40; do python3 $VT $A/$a.obj > $A/$a.patched.txt 2>&1; done
ck "A patched: 0x008808E0 finds the retail tables, GATE2 OK" "[ \$(nf $A/008808e0.patched.txt) = 0 ] && tail -1 $A/008808e0.patched.txt | grep -qx 'GATE2 OK'"
ck "A patched: 0x00884BC0 finds the retail tables, GATE2 OK" "[ \$(nf $A/00884bc0.patched.txt) = 0 ] && tail -1 $A/00884bc0.patched.txt | grep -qx 'GATE2 OK'"
[ -f $A/00447a40.unpatched.txt ] && ck "A control: a .?AV class (0x00447A40) keeps its verdict" "diff -q <(sed 's/^[0-9a-f]*\.obj //' $A/00447a40.unpatched.txt) <(sed 's/^[0-9a-f]*\.obj //' $A/00447a40.patched.txt) >/dev/null"

echo "== B. strongdef_check.py units and anonymous namespaces (patch 02)"
B=$OUT/B; mkdir -p $B/k; : > $B/k/FILES.tsv
printf '00c645d0\t?SetEAX4ContextDistanceFactor@CEAXListener@@AAEHM@Z\n00857250\t??RCThingFilter_CombatCanCollideOrInteractWithThing@?A0xad05d24c@@QBE_NABVCThing@@@Z\n' > $B/selves.tsv
run() { rm -rf $B/$1; mkdir -p $B/$1; python3 $SD $B/k $B/$1 --selves $B/selves.tsv > $B/$1.log 2>&1; echo $?; }
if pre 02_strongdef_units_anon.patch; then
  rc=$(run unpatched)
  ck "B1 unpatched: 0x00C645D0 v its own unit's thin row 0x00C67AE0 reads CLASH" "[ $rc = 1 ] && grep -qP '^CLASH\t0x00C645D0 new self.*v 0x00C67AE0' $B/unpatched/STRONGDEF.txt"
  ck "B2 unpatched: 0x00857250 reads NOCOPY" "grep -qP '^NOCOPY\t0x00857250' $B/unpatched/STRONGDEF.txt"
  apply 02_strongdef_units_anon.patch
fi
rc=$(run patched)
ck "B1 patched: no clash (one unit, one object)" "[ $rc = 0 ] && ! grep -q '^CLASH' $B/patched/STRONGDEF.txt"
ck "B2 patched: 0x00857250 reads ANON" "grep -qP '^ANON\t0x00857250' $B/patched/STRONGDEF.txt"

[ $fails = 0 ] && echo TEST_TOOLS02E_OK || { echo "TEST_TOOLS02E_FAIL $fails"; exit 1; }
