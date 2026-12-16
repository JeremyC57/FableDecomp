#!/bin/bash
# N1_TOOLS5 test: orphan_check.py derives census tokens for every operator / special-member code, then TEST_N1_TOOLS5_OK.
#   test_n1_tools5.sh WT [OUT]     (PARTS="A B" by default; WT: a clean worktree with kit N1_K6O in pending/, never the shared checkout)
#   A. tokens() on a table of spellings: ??M / ??R / ??8 / ??B / ??_R0 / ??_R1 / ??_R4 / ??__E now give their class; ??0 / ??1 / ??_G /
#      ??_7 / plain members keep their old tokens; string literals and global operators still give none.
#   B. kit N1_K6O through the shared gate: unpatched, step 3d reads 0 landed candidate objects; patched, it reads the landed definers of
#      ??MCCharString@@QBE_NABV0@@Z (every row of the N1_K6O census MCCHARSTRING_EMITTERS.tsv that defines it appears in ORPHANS.tsv).
set -o pipefail
: "${S:?set S}"; WT=$(cd "${1:?worktree}" && pwd); OUT=${2:-$S/names10/n1_tools5_test}; PARTS=${PARTS:-"A B"}; N=$(cd "$(dirname "$0")" && pwd)
[ "$(realpath "$WT")" != /home/user/FableDecomp ] || { echo "WT must be a separate worktree"; exit 2; }
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$WT W=$WT S; echo "FABLE_ROOT=$FABLE_ROOT"; cd "$WT" || exit 2
[ -z "$(git status --porcelain -- rebuild tools)" ] || { echo "worktree has changes under rebuild/ or tools/"; exit 2; }
rm -rf "$OUT"; mkdir -p "$OUT"; fails=0; ck() { if eval "$2"; then echo "ok   $1"; else echo "FAIL $1"; fails=$((fails+1)); fi; }
OC=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/orphan_check.py; KD=rebuild/candidates/manual/pending/2026-12-15_plan3
tok() { python3 - "$1" <<'PY'
import re,sys
src=open(sys.argv[1]).read(); a=src.index('OPC =') if 'OPC =' in src else src.index('def tokens')
ns={'re':re}; exec(src[a:src.index('bysrc = {}')],ns)
for s in ['??MCCharString@@QBE_NABV0@@Z','??RCGossipeeFilter@CAIStateGroupX@@QBE_NPAVCThing@@@Z','??R?$CCompareString@VCFoo@@@@QBE_NABVCCharString@@0@Z','??8CFoo@@QBE_NABV0@@Z','??BCFoo@@QBEPAXXZ','??_R0?AVCFoo@@@8','??_R1A@?0A@EA@CFoo@@8','??_R4CFoo@@6B@','??__ECFooInstance@@YAXXZ','??0CFoo@@QAE@XZ','??1CBaseClass@NFactory006ac910@@QAE@XZ','??_GCFoo@@UAEPAXI@Z','??_7CFoo@@6B@','?Get@CFoo@@QAEHXZ','??_C@_05ABC@hello?$AA@','??2@YAPAXI@Z']:
    print(s+'\t'+','.join(ns['tokens'](s)))
PY
}
if [[ " $PARTS " == *" A "* ]]; then
  tok $OC > $OUT/A_unpatched.tsv; git apply "$N/patches/"*.patch; tok $OC > $OUT/A_patched.tsv; git checkout -q -- tools
  exp=$'??MCCharString@@QBE_NABV0@@Z\tCCharString\n??RCGossipeeFilter@CAIStateGroupX@@QBE_NPAVCThing@@@Z\tCGossipeeFilter,CAIStateGroupX\n??R?$CCompareString@VCFoo@@@@QBE_NABVCCharString@@0@Z\tCCompareString\n??8CFoo@@QBE_NABV0@@Z\tCFoo\n??BCFoo@@QBEPAXXZ\tCFoo\n??_R0?AVCFoo@@@8\tCFoo\n??_R1A@?0A@EA@CFoo@@8\tCFoo\n??_R4CFoo@@6B@\tCFoo\n??__ECFooInstance@@YAXXZ\tCFooInstance'
  ck "A operator codes give their class (patched)" "[ \"\$(head -9 $OUT/A_patched.tsv)\" = \"\$exp\" ]"
  ck "A ??0 / ??1 / ??_G / ??_7 / members / literals / global new unchanged" "[ \"\$(tail -7 $OUT/A_patched.tsv)\" = \"\$(tail -7 $OUT/A_unpatched.tsv)\" ]"
  ck "A unpatched gives no token for ??M (the N1_K6O miss)" "grep -qP '^\?\?MCCharString@@QBE_NABV0@@Z\t$' $OUT/A_unpatched.tsv"
fi
if [[ " $PARTS " == *" B "* ]]; then
  bash $KD/N1_K6O/land_check.sh $OUT/B_unpatched > $OUT/B_unpatched.log 2>&1; git checkout -q -- rebuild tools; git clean -fdq rebuild/src rebuild/tests
  git apply "$N/patches/"*.patch; bash $KD/N1_K6O/land_check.sh $OUT/B_patched > $OUT/B_patched.log 2>&1; git checkout -q -- rebuild tools; git clean -fdq rebuild/src rebuild/tests
  ck "B unpatched: 0 landed candidate objects" "grep -q 'orphan check: 0 landed candidate objects' $OUT/B_unpatched.log"
  awk -F'\t' '$2 ~ /^\(sec/ {print $1}' $KD/N1_K6O/logs/MCCHARSTRING_EMITTERS.tsv | sort > $OUT/B_emitters.txt
  awk -F'\t' '$1=="??MCCharString@@QBE_NABV0@@Z" && $3=="defines" {print $2}' $OUT/B_patched/ORPHANS.tsv | sort -u > $OUT/B_found.txt
  ck "B patched: the narrowed census holds every census emitter and leaf row ($(wc -l < $OUT/B_emitters.txt))" "[ -z \"\$(comm -23 $OUT/B_emitters.txt $OUT/B_found.txt)\" ]"
  echo "B patched: $(grep 'landed candidate objects' $OUT/B_patched.log); found $(wc -l < $OUT/B_found.txt) definers of ??MCCharString"
fi
if [ $fails = 0 ]; then echo TEST_N1_TOOLS5_OK; else echo "TEST_N1_TOOLS5_FAIL ($fails)"; exit 1; fi
