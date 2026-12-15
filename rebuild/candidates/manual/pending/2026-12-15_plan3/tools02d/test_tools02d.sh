#!/bin/bash
# tools02d test: the three patches, each against a replayed case, then TEST_TOOLS02D_OK.
#   test_tools02d.sh WT [OUT]
#     WT   a worktree of this repo with nothing changed under rebuild/ or tools/ (it is checked out detached at the commits below;
#          never the shared checkout). Patches the test applies are reverted at the end.
#     OUT  scratch output dir (default $S/names3/tools02d_test; wiped)
# Lane env: S set, the wine env (sourced here), the census cache $S/census/cache (read only).
#   A. patches/01 (kit/strongdef_check.py + land_check.sh step 6b, S2_CST-2), at ad2a263258:
#      A1 K07's dropped UpdateTransaction home 0x0055FB80 (its staged source at bd0c23ea67): the applied 6b passes it (the gap), the
#         patched 6b stops on 0x00560D00's strong copy of the new self;
#      A2..A5 planted pick-any cases on two landed objects (0x00561450 home, 0x005615C0 candidate, both kit objects, a planted new self
#         ??1LHString@@QAE@XZ): identical copies pass (SAME); one flipped byte stops (DIFFERENT); a T3 `pick-any debt (copy)` line with the
#         home first in link order passes (DEBT); the same line with the roles swapped (the emitter first) stops; a referenced different copy stops although booked (A4b);
#      A6 the --selves retro mode on 0x00560D00's case: the landed home compiled from the tree.
#   B. patches/02 (naming_status.py: a ??_7 address whose RTTI type descriptor names another class is rtti_conflict): the tracker at
#      ad2a263258 with and without the patch; exactly the measured moves (B_MOVES below), every one on a ??_7 address.
#   C. patches/03 (respell_batch.py --headers, the K07-7 prediction fix and the HEAD grade on SELF_SYMBOLS lines):
#      C1 the S2_HDRA replay at 6d78a298a4^ (its two headers and 18 tests staged, the kit lines from its RENAME.tsv): the applied tool
#         refuses the header change; the patched one finds 22 includers, proves 22 rows with 21 moves and the tracker check matching, and
#         the kit it writes equals the landed S2_HDRA kit (RENAME / TABLE_CHANGES / SELF_SYMBOLS / FILES fields, EXPECTED_MOVES and every
#         staged file; notes and FILES column 4 aside);
#      C2 the K07-7 case at ad2a263258 (K07's 0x00A24A80 line, --auto: the binder 0x00B393D0 is respelt, the const self is not): the
#         applied tool predicts a move the tracker does not make; the patched one predicts none and matches.
set -o pipefail
: "${S:?set S}"; WT=$(cd "${1:?worktree}" && pwd); OUT=${2:-$S/names3/tools02d_test}
N=$(cd "$(dirname "$0")" && pwd); REPO=${REPO:-$(git -C "$N" rev-parse --show-toplevel 2>/dev/null || echo /home/user/FableDecomp)}
[ "$(realpath "$WT")" != /home/user/FableDecomp ] && [ "$WT" != "$REPO" ] || { echo "WT must be a separate worktree"; exit 2; }
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$WT W=$WT S
cd "$WT" || exit 2
[ -z "$(git status --porcelain -- rebuild tools)" ] || { echo "worktree has changes under rebuild/ or tools/"; exit 2; }
rm -rf "$OUT"; mkdir -p "$OUT"; fails=0; APPLIED=""; PARTS=${PARTS:-ABC}   # PARTS=A (or B, C, AB ...) runs some parts only
ck() { if eval "$2"; then echo "ok   $1"; else echo "FAIL $1"; fails=$((fails+1)); fi; }
cleanup() { cd "$WT"; for p in $APPLIED; do git apply -R $N/patches/$p 2>/dev/null; done; git checkout -q -- rebuild 2>/dev/null; }
trap cleanup EXIT
apply() { if git apply --check -R $N/patches/$1 2>/dev/null; then echo "note: $1 is already applied"; return 1; fi
  git apply $N/patches/$1 || { echo "FAIL $1 does not apply"; exit 1; }; APPLIED="$1 $APPLIED"; return 0; }
unapply() { git apply -R $N/patches/$1 && APPLIED=$(echo " $APPLIED " | sed "s/ $1 / /"); }
KT=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit
flags() { python3 - "$1" <<'PY'
import re, sys
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", b))
    if kv.get('Address', '').lower() == sys.argv[1]: print(kv['Source'], *[f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')])
PY
}
cc() { # cc ADDR OBJ [SOURCE_TEXT_FILE]: the row's catalog compile, of the tree's source or of the given text
  local f=($(flags $1)); local src=rebuild/src/compiled/${f[0]}; mkdir -p $(dirname $2)
  [ -n "${3:-}" ] && cp "$3" $src
  python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $src $2 "${f[@]:1}" >/dev/null 2>&1; local rc=$?
  git checkout -q -- rebuild/src; [ $rc = 0 ] && [ -f $2 ]; }
lv() { echo $1/lv/${2:0:2}/${2:2:2}/$2/$2.obj; }

if [[ $PARTS == *A* ]]; then
# ---------------- A. strongdef (patch 01)
echo "== A. strongdef_check.py new-self pass (patch 01)"
git checkout -q --detach ad2a263258 || exit 2
A=$OUT/A; mkdir -p $A/k1 $A/r1
git show bd0c23ea67:rebuild/candidates/manual/pending/2026-12-15_plan3/K07/stage/rebuild/src/compiled/00/55/CTCHeroOnlineScoreboard_UpdateTransaction_0055fb80.cpp > $A/0055fb80.cpp
git show bd0c23ea67:rebuild/candidates/manual/pending/2026-12-15_plan3/K07/SELF_SYMBOLS.tsv | grep -P '^0055fb80\t' > $A/k1/SELF_SYMBOLS.tsv; : > $A/k1/FILES.tsv
cc 0055fb80 $(lv $A/r1 0055fb80) $A/0055fb80.cpp || { echo "FAIL compile 0x0055FB80"; exit 1; }
if apply 01_strongdef_new_selves.patch; then
  unapply 01_strongdef_new_selves.patch
  python3 $KT/strongdef_check.py $A/k1 $A/r1 0055fb80 > $A/a1_applied.log 2>&1; rc=$?
  ck "A1 the applied 6b passes 0x0055FB80 (the S2_CST-2 gap)" "[ $rc = 0 ]"
  apply 01_strongdef_new_selves.patch
fi
rm -rf $A/r1/sd; python3 $KT/strongdef_check.py $A/k1 $A/r1 0055fb80 > $A/a1.log 2>&1; rc=$?
ck "A1 the patched 6b stops on 0x00560D00's strong copy" "[ $rc = 1 ] && grep -qP '^CLASH\t0x0055FB80 new self \(strong\) v 0x00560D00 \(strong\)' $A/r1/STRONGDEF.txt"
# A2..A5: planted pick-any cases
SYM='??1LHString@@QAE@XZ'; H=00561450; X=005615c0
mkdir -p $A/k2; : > $A/k2/FILES.tsv; printf '%s\t%s\tRELOCATION_MATCH\t%s\n' $H "$SYM" "$SYM" > $A/k2/SELF_SYMBOLS.tsv
cc $H $A/$H.obj && cc $X $A/$X.obj || { echo "FAIL compile planted objects"; exit 1; }
python3 - $A/$X.obj "$SYM" $A/$X.flip.obj <<'PY'
import sys, struct
d = bytearray(open(sys.argv[1], 'rb').read()); want = sys.argv[2]
_, nsec, _, symp, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0); strt = symp + nsym * 18; i = 0
def nm(o):
    r = bytes(d[o:o + 8])
    if r[:4] == b'\0\0\0\0': off = struct.unpack_from('<I', r, 4)[0]; return bytes(d[strt + off:d.index(b'\0', strt + off)]).decode('latin1')
    return r.rstrip(b'\0').decode('latin1')
while i < nsym:
    o = symp + i * 18; val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8)
    if nm(o) == want and sec > 0 and cls == 2:
        s = struct.unpack_from('<8sIIIIIIHHI', d, 20 + opt + (sec - 1) * 40); size, ptr = s[3], s[4]; d[ptr + size - 1] ^= 1
        open(sys.argv[3], 'wb').write(d); sys.exit(0)
    i += 1 + naux
sys.exit('symbol not found')
PY
[ $? = 0 ] || { echo "FAIL could not plant the flipped copy"; exit 1; }
run2() { # run2 NAME CANDIDATE_OBJ [T3 line]: the planted kit with the home and the candidate as kit objects
  local R=$A/$1; rm -rf $R; mkdir -p $(dirname $(lv $R $H)) $(dirname $(lv $R $X)); cp $A/$H.obj $(lv $R $H); cp $2 $(lv $R $X)
  rm -f $A/k2/T3_ADD.tsv; [ -n "${3:-}" ] && printf 'source\taddress\tunit\treason\n%s\n' "$3" > $A/k2/T3_ADD.tsv
  python3 $KT/strongdef_check.py $A/k2 $R $H $X > $R.log 2>&1; echo $?; }
rc=$(run2 a2 $A/$X.obj)
ck "A2 identical pick-any copies pass (SAME)" "[ $rc = 0 ] && grep -qP '^SAME\t0x00561450 new self \(pickany\) v 0x005615C0 \(pickany\).*IDENTICAL' $A/a2/STRONGDEF.txt"
rc=$(run2 a3 $A/$X.flip.obj)
ck "A3 a different pick-any copy with no T3 line stops" "[ $rc = 1 ] && grep -qP '^CLASH\t0x00561450 new self \(pickany\) v 0x005615C0 \(pickany\).*DIFFERENT, no T3' $A/a3/STRONGDEF.txt"
rc=$(run2 a4 $A/$X.flip.obj "$(printf 'test\t0x00561450\tpick-any debt (copy)\tplanted: emitted by 1 row(s): 005615c0 ;')")
ck "A4 the same copy booked as T3 pick-any debt, home first in link order, passes (DEBT)" "[ $rc = 0 ] && grep -qP '^DEBT\t0x00561450 new self.*v 0x005615C0' $A/a4/STRONGDEF.txt"
# A4b: a referenced DIFFERENT copy stops even when booked (EXTRA_RULES caller-copy rule): the string literal both leaves use
SYM2='??_C@_06CFHDCHA@SID?3OK?$AA@'
printf '%s\t%s\tRELOCATION_MATCH\t%s\n' $H "$SYM2" "$SYM2" > $A/k2/SELF_SYMBOLS.tsv
cp $A/$X.obj $A/$X.flip2.obj
python3 - $A/$X.flip2.obj "$SYM2" <<'PY'
import sys, struct
p, want = sys.argv[1:]; d = bytearray(open(p, 'rb').read())
_, nsec, _, symp, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0); strt = symp + nsym * 18; i = 0
def nm(o):
    r = bytes(d[o:o + 8])
    if r[:4] == b'\0\0\0\0': off = struct.unpack_from('<I', r, 4)[0]; return bytes(d[strt + off:d.index(b'\0', strt + off)]).decode('latin1')
    return r.rstrip(b'\0').decode('latin1')
while i < nsym:
    o = symp + i * 18; val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8)
    if nm(o) == want and sec > 0 and cls == 2:
        s = struct.unpack_from('<8sIIIIIIHHI', d, 20 + opt + (sec - 1) * 40); d[s[4]] ^= 1; open(p, 'wb').write(d); sys.exit(0)
    i += 1 + naux
sys.exit('symbol not found')
PY
rc=$(run2 a4b $A/$X.flip2.obj "$(printf 'test\t0x00561450\tpick-any debt (copy)\tplanted: emitted by 1 row(s): 005615c0 ;')")
ck "A4b a referenced different copy stops although booked" "[ $rc = 1 ] && grep -qP '^CLASH\t0x00561450 new self.*v 0x005615C0.*DIFFERENT and referenced in 0x005615C0' $A/a4b/STRONGDEF.txt"
printf '%s\t%s\tRELOCATION_MATCH\t%s\n' $H "$SYM" "$SYM" > $A/k2/SELF_SYMBOLS.tsv
# A5: roles swapped: the home is 0x005615C0 (later in the catalog) and the emitter 0x00561450 links first
printf '%s\t%s\tRELOCATION_MATCH\t%s\n' $X "$SYM" "$SYM" > $A/k2/SELF_SYMBOLS.tsv
R=$A/a5; mkdir -p $(dirname $(lv $R $H)) $(dirname $(lv $R $X)); python3 - $A/$X.flip.obj $(lv $R $X) <<'PY'
import shutil, sys; shutil.copy(sys.argv[1], sys.argv[2])
PY
cp $A/$H.obj $(lv $R $H); printf 'source\taddress\tunit\treason\ntest\t0x005615C0\tpick-any debt (copy)\tplanted: emitted by 1 row(s): 00561450 ;\n' > $A/k2/T3_ADD.tsv
python3 $KT/strongdef_check.py $A/k2 $R $H $X > $R.log 2>&1; rc=$?
ck "A5 a T3 line whose emitter links before the home stops" "[ $rc = 1 ] && grep -qP '^CLASH\t0x005615C0 new self.*v 0x00561450.*no T3 pick-any debt line with the home first' $R/STRONGDEF.txt"
# A6: --selves (the retro screen): the K07 case on HEAD's own home object, with the new spelling planted in the home's source
R=$A/a6; mkdir -p $R/k; : > $R/k/FILES.tsv; printf '0055fb80\t?UpdateTransaction@CTCHeroOnlineScoreboard@@AAE?AW4ENetworkSuccess@1@XZ\n' > $R/selves.tsv
f=($(flags 0055fb80)); cp $A/0055fb80.cpp rebuild/src/compiled/${f[0]}
python3 $KT/strongdef_check.py $R/k $R --selves $R/selves.tsv > $R.log 2>&1; rc=$?; git checkout -q -- rebuild/src
ck "A6 --selves compiles the landed home and finds the same clash" "[ $rc = 1 ] && grep -qP '^CLASH\t0x0055FB80 new self \(strong\) v 0x00560D00' $R/STRONGDEF.txt"
fi

if [[ $PARTS == *B* ]]; then
# ---------------- B. naming_status vft basis (patch 02)
echo "== B. naming_status.py RTTI type descriptors (patch 02)"
B_MOVES="0124c5cc agree_unverified rtti_conflict
01257164 agree_unverified rtti_conflict
01257178 agree_unverified rtti_conflict
0125718c agree_unverified rtti_conflict
012571a0 agree_unverified rtti_conflict
01289890 agree_pdb rtti_conflict
0129c75c agree_pdb rtti_conflict
0129f3e4 agree_pdb rtti_conflict
0129f644 agree_unverified agree_pdb
0129f650 split_unknown split_fixable
012a81b8 agree_pdb rtti_conflict"
git checkout -q --detach ad2a263258 || exit 2
B=$OUT/B; mkdir -p $B
if git apply --check -R $N/patches/02_naming_status_vft_typedesc.patch 2>/dev/null; then echo "FAIL patch 02 is already applied (B needs the unpatched tracker first)"; fails=$((fails+1)); else
  python3 tools/decomp_pipeline/naming_status.py --out $B/o0 --dump-rec $B/r0.json > $B/r0.log 2>&1 || { echo "FAIL tracker (unpatched)"; exit 1; }
  apply 02_naming_status_vft_typedesc.patch
  python3 tools/decomp_pipeline/naming_status.py --out $B/o1 --dump-rec $B/r1.json > $B/r1.log 2>&1 || { echo "FAIL tracker (patched)"; exit 1; }
  unapply 02_naming_status_vft_typedesc.patch
  python3 - $B/r0.json $B/r1.json rebuild/manifest/rtti-vtables-full.tsv > $B/moves.txt <<'PY'
import json, sys
a, b = json.load(open(sys.argv[1])), json.load(open(sys.argv[2])); st = lambda x: x.get('status') if isinstance(x, dict) else x
vt = {l.split('\t')[1].lower() for l in open(sys.argv[3]).read().splitlines() if l.count('\t') > 1}
for k in sorted(set(a) | set(b)):
    if st(a.get(k)) != st(b.get(k)): print(k, st(a.get(k)), st(b.get(k)), 'vft' if k in vt else 'NOT_A_VFTABLE')
PY
  ck "B the patched tracker makes exactly the 11 measured moves" "[ \"$(cut -d' ' -f1-3 $B/moves.txt)\" = \"$B_MOVES\" ]"
  ck "B every move is on an RTTI vftable address" "! grep -q NOT_A_VFTABLE $B/moves.txt"
  ck "B 0x0129C75C now reads rtti_other (RTTI: CTBaseSingleton<CCodeSectionManager>)" "python3 -c \"import json,sys; r=json.load(open('$B/r1.json'))['0129c75c']; sys.exit(0 if r['vft_basis']=='rtti_other' else 1)\""
fi
fi

if [[ $PARTS == *C* ]]; then
# ---------------- C. respell_batch (patch 03)
echo "== C. respell_batch.py --headers, K07-7, HEAD grade (patch 03)"
NB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch; C=$OUT/C; mkdir -p $C/ptool
git checkout -q --detach ad2a263258 || exit 2
cp $NB/respell_batch.py $NB/census_pairs.py $C/ptool/
( cd $C/ptool && sed -E 's#^(---|\+\+\+) [ab]/.*/respell_batch.py#\1 respell_batch.py#' $N/patches/03_respell_batch_headers_prediction.patch | patch -s -p0 ) || { echo "FAIL patch 03 does not apply to respell_batch.py at ad2a263258"; exit 1; }
cp $NB/respell_batch.py $C/applied_tool.py; cp $NB/census_pairs.py $C/
# C2 first (same commit as A and B)
printf 'address\tstatus\tfamily\tgroup\tkind\tside\ttarget_or_best\towner_rows\tflags\n00a24a80\tsplit_fixable\tB1_fixable_access\tC3DMeshInfo\taccess\tX_self\t?BeginLoadingStats@C3DMeshInfo@@QBEX_N@Z\t00a24a80,00b393d0\t\n' > $C/k77.tsv
for nm in applied patched; do tool=$C/applied_tool.py; [ $nm = patched ] && tool=$C/ptool/respell_batch.py
  python3 $tool prep $C/k77.tsv $C/k77_$nm --auto > $C/k77_$nm.prep.log 2>&1 || { echo "FAIL C2 $nm prep"; fails=$((fails+1)); continue; }
  python3 $tool build $C/k77.tsv $C/k77_$nm --kit-id K77 > $C/k77_$nm.build.log 2>&1; git checkout -q -- rebuild; done
ck "C2 applied: the binder is proven and the tracker check mismatches (the K07-7 gap)" "grep -q '1 rows proven.*1 mismatches' $C/k77_applied.build.log"
ck "C2 patched: no move is predicted and the tracker check matches" "grep -q '1 rows proven.*0 predicted moves (tracker check: matches' $C/k77_patched.build.log"
# C1: the S2_HDRA replay
K=$REPO/rebuild/candidates/manual/pending/2026-12-15_plan3/S2_HDRA
git checkout -q --detach 6d78a298a4^ || exit 2
python3 - $K $C/hdra.tsv <<'PY'
import sys; K, out = sys.argv[1:]
R = [l.split('\t') for l in open(K + '/RENAME.tsv').read().splitlines()[1:]]
with open(out, 'w') as o:
    o.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
    for x, p, a, n in R: o.write('%s\tE2_rtti_emit_letters\tletters_virtual\tself\trespell_existing_model\t%s\t%s\t\n' % (a, p, a))
PY
stage_hdra() { awk -F'\t' 'NR>1 && ($1 ~ /^rebuild\/include\// || $1 ~ /^rebuild\/tests\//) {print $1}' $K/FILES.tsv | while read p; do cp $K/stage/$p $p; done; }
for nm in applied patched; do tool=$C/applied_tool.py; [ $nm = patched ] && tool=$C/ptool/respell_batch.py; ex=""; [ $nm = patched ] && ex=--headers
  python3 $tool prep $C/hdra.tsv $C/hdra_$nm > $C/hdra_$nm.prep.log 2>&1 || { echo "FAIL C1 $nm prep"; fails=$((fails+1)); continue; }
  stage_hdra; python3 $tool build $C/hdra.tsv $C/hdra_$nm $ex --kit-id S2_HDRA > $C/hdra_$nm.build.log 2>&1; echo $? > $C/hdra_$nm.rc; git checkout -q -- rebuild; done
ck "C1 applied: a header change is not built" "[ \"$(cat $C/hdra_applied.rc)\" != 0 ] || ! grep -q '22 rows proven' $C/hdra_applied.build.log"
H=$C/hdra_patched
ck "C1 patched: 22 includers of 2 headers" "grep -q -- '--headers: 22 includers of 2 headers, 22 differ' $H.build.log"
ck "C1 patched: 22 rows proven, 21 moves, the tracker check matches" "grep -q '22 rows proven.*21 predicted moves (tracker check: matches (21 moves))' $H.build.log"
same() { diff <(cut -f$1 $H/$2 | sort) <(cut -f$1 $K/$2 | sort) > /dev/null; }
ck "C1 RENAME.tsv old/new/address equal S2_HDRA's" "same 1-3 RENAME.tsv"
ck "C1 TABLE_CHANGES.tsv action/symbol/target/witness equal S2_HDRA's" "same 1-4 TABLE_CHANGES.tsv"
ck "C1 SELF_SYMBOLS.tsv equals S2_HDRA's (grade column included: MATCH)" "same 1-4 SELF_SYMBOLS.tsv"
ck "C1 FILES.tsv path/sha1/kind/head_sha1 equal S2_HDRA's" "same 1,2,5,6 FILES.tsv"
ck "C1 EXPECTED_MOVES.tsv equals S2_HDRA's" "cmp -s $H/EXPECTED_MOVES.tsv $K/EXPECTED_MOVES.tsv"
ck "C1 every staged file equals S2_HDRA's" "( for p in \$(awk -F'\t' 'NR>1{print \$1}' $K/FILES.tsv); do cmp -s $H/stage/\$p $K/stage/\$p || exit 1; done )"
fi

[ $fails = 0 ] && echo TEST_TOOLS02D_OK || { echo "TEST_TOOLS02D_FAIL $fails"; exit 1; }
