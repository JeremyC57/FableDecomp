#!/bin/bash
# N1_TOOLS4 test: gate step 1's asm test (kit/asm_policy.py), both sides, then TEST_N1_TOOLS4_OK.
#   test_n1_tools4.sh WT [OUT]      (PARTS="A B C" by default)
#     WT   a worktree of this repo with nothing changed under rebuild/ or tools/ (never the shared checkout). Part C applies the two
#          patches, stages two scratch kits, runs the shared gate, and resets WT to its HEAD at the end.
#     OUT  scratch output dir (default $S/names10/n1_tools4_test; wiped)
#   A. fixtures/ in a scratch root (tools/ linked to WT's): accepted -- a comment-only header mention, a helper header (Retail-asm-helper,
#      purity evidence, asm only in the FABLE_PORTABLE-off branch, a portable dual-path test); rejected -- a row source with `__asm` in a
#      comment and in code, a test with `naked`, a header with bare asm (no FABLE_PORTABLE branch), one without the helper tag, one with
#      `_emit`, one with no dual-path test.
#   B. WT's own tree: every file outside rebuild/include/ that step 1's old grep flags is rejected by asm_policy.py and every file it does
#      not flag passes (the two read one regex); the rebuild/include headers that spell asm are graded and listed (accepted / rejected).
#   C. the shared gate on WT with the patches: kit T4POS stages a comment line in engine/GFFloatToLongNear.h (an ASM_RULES helper) and
#      passes step 1 (unpatched it stops there: `banned text`); kit T4NEG stages a row source with `__asm` in a comment and stops at step 1.
set -o pipefail
: "${S:?set S}"; WT=$(cd "${1:?worktree}" && pwd); OUT=${2:-$S/names10/n1_tools4_test}; PARTS=${PARTS:-"A B C"}
N=$(cd "$(dirname "$0")" && pwd)
[ "$(realpath "$WT")" != /home/user/FableDecomp ] || { echo "WT must be a separate worktree"; exit 2; }
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$WT W=$WT S PYTHONDONTWRITEBYTECODE=1
echo "FABLE_ROOT=$FABLE_ROOT"
cd "$WT" || exit 2
[ -z "$(git status --porcelain -- rebuild tools)" ] || { echo "worktree has changes under rebuild/ or tools/"; exit 2; }
rm -rf "$OUT"; mkdir -p "$OUT"; fails=0
ck() { if eval "$2"; then echo "ok   $1"; else echo "FAIL $1"; fails=$((fails+1)); fi; }
git apply --check "$N/patches/"*.patch || { echo "patches do not apply"; exit 2; }
git apply "$N/patches/"*.patch
AP=$WT/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/asm_policy.py

if [[ " $PARTS " == *" A "* ]]; then
  R=$OUT/root; mkdir -p $R/rebuild/include/engine $R/rebuild/src/compiled/00/00 $R/rebuild/tests/00/00 $R/rebuild/tests/portable
  ln -s "$WT/tools" $R/tools
  for h in h_comment_only h_helper_ok h_bare_asm h_no_helper_tag h_emit h_no_test; do cp $N/fixtures/$h.h $R/rebuild/include/engine/; done
  cp $N/fixtures/t_portable.cpp $R/rebuild/tests/portable/test_fixture.cpp
  cp $N/fixtures/row_asm_comment.cpp $N/fixtures/row_asm_code.cpp $R/rebuild/src/compiled/00/00/
  cp $N/fixtures/test_naked.cpp $R/rebuild/tests/00/00/
  acc() { (cd $R && python3 -I $AP --root . "$1") > $OUT/A_$(basename $1).txt 2>&1; }
  for f in rebuild/include/engine/h_comment_only.h rebuild/include/engine/h_helper_ok.h; do ck "A accept $f" "acc $f"; done
  for f in rebuild/src/compiled/00/00/row_asm_comment.cpp rebuild/src/compiled/00/00/row_asm_code.cpp rebuild/tests/00/00/test_naked.cpp \
           rebuild/include/engine/h_bare_asm.h rebuild/include/engine/h_no_helper_tag.h rebuild/include/engine/h_emit.h \
           rebuild/include/engine/h_no_test.h; do ck "A reject $f" "! acc $f"; done
  ck "A reasons: bare asm is outside the FABLE_PORTABLE-off branch" "grep -q 'no FABLE_PORTABLE twin' $OUT/A_h_bare_asm.h.txt"
  ck "A reasons: no helper tag" "grep -q 'Retail-asm-helper' $OUT/A_h_no_helper_tag.h.txt"
  ck "A reasons: _emit" "grep -q '_emit in a shared header' $OUT/A_h_emit.h.txt"
  ck "A reasons: no dual-path test" "grep -q 'no dual-path test' $OUT/A_h_no_test.h.txt"
  ck "A reasons: row comment mention" "grep -q 'banned text (row source' $OUT/A_row_asm_comment.cpp.txt"
  cat $OUT/A_*.txt > $OUT/A_all.txt
fi

if [[ " $PARTS " == *" B "* ]]; then
  grep -rlE '__asm|\bnaked\b|\b_emit\b' rebuild/src rebuild/tests 2>/dev/null | sort > $OUT/B_grep_hits.txt
  : > $OUT/B_disagree.txt
  while read -r f; do python3 -I $AP --root . "$f" > /dev/null && echo "$f" >> $OUT/B_disagree.txt; done < $OUT/B_grep_hits.txt
  ck "B every old-grep hit outside rebuild/include is rejected ($(wc -l < $OUT/B_grep_hits.txt) files)" "[ ! -s $OUT/B_disagree.txt ]"
  ls rebuild/src/compiled/00/40/*.cpp | head -200 | grep -v -x -F -f $OUT/B_grep_hits.txt > $OUT/B_sample_clean.txt
  ck "B 200 rows without the old grep's text pass" "python3 -I $AP --root . \$(cat $OUT/B_sample_clean.txt) > $OUT/B_sample.txt"
  : > $OUT/B_headers.tsv
  for f in $(grep -rlE '__asm|\bnaked\b|\b_emit\b' rebuild/include | sort); do
    if python3 -I $AP --root . "$f" > $OUT/B_h.txt; then echo -e "accepted\t$f" >> $OUT/B_headers.tsv
    else echo -e "rejected\t$f\t$(head -1 $OUT/B_h.txt | sed 's/^[^:]*://')" >> $OUT/B_headers.tsv; fi
  done
  echo "B headers: $(grep -c ^accepted $OUT/B_headers.tsv) accepted, $(grep -c ^rejected $OUT/B_headers.tsv) rejected (B_headers.tsv)"
  ck "B the ASM_RULES examples are accepted" "! grep -P '^rejected\t.*(GFFloatToLongNear|GFFloatToLongFloor|GFFloatToLongCeil|GFFastFloatToLong|GFPackFloat|FtoL|EnlargedUnsignedDivide)\.h' $OUT/B_headers.tsv"
fi

if [[ " $PARTS " == *" C "* ]]; then
  KD=rebuild/candidates/manual/pending/2026-12-15_plan3
  mk() {   # mk KIT PATH : a kit that replaces PATH with its HEAD text plus the fixture line in $3
    local k=$1 p=$2 line=$3; mkdir -p $KD/$k/stage/$(dirname $p) $KD/$k/logs
    for t in $KD/N1_DISF/*.tsv $KD/N1_DISF/*.txt; do head -1 $t | grep -q $'\t' && head -1 $t > $KD/$k/$(basename $t) || : > $KD/$k/$(basename $t); done
    { head -1 $p; echo "$line"; tail -n +2 $p; } > $KD/$k/stage/$p
    printf 'staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n%s\t%s\t%s\tstage/%s\treplace\t%s\n' "$p" \
      "$(sha1sum $KD/$k/stage/$p | cut -c1-40)" "$(wc -l < $KD/$k/stage/$p)" "$p" "$(sha1sum $p | cut -c1-40)" > $KD/$k/FILES.tsv
    printf 'address\tleaf\n' > $KD/$k/OWNERS.tsv; printf 'address\tfrom\tto\n' > $KD/$k/EXPECTED_MOVES.tsv
    printf 'action\tsymbol\ttarget\twitness\tnote\n' > $KD/$k/TABLE_CHANGES.tsv; : > $KD/$k/rows.txt; : > $KD/$k/ROWS.txt
    cp $KD/N1_DISF/land_check.sh $KD/$k/land_check.sh; }
  mk T4POS rebuild/include/engine/GFFloatToLongNear.h '// (N1_TOOLS4 test fixture line: a comment; the helper keeps its __asm under the FABLE_PORTABLE-off branch)'
  R1=$(ls rebuild/src/compiled/00/40/*.cpp | head -1)
  mk T4NEG $R1 '// (N1_TOOLS4 test fixture line: a row comment that says __asm)'
  rs() { git checkout -q -- rebuild tools; rm -f $AP; }   # back to HEAD's tools (the new file is untracked)
  bash $KD/T4POS/land_check.sh $OUT/C_pos > $OUT/C_pos.log 2>&1; rs; git apply "$N/patches/"*.patch
  bash $KD/T4NEG/land_check.sh $OUT/C_neg > $OUT/C_neg.log 2>&1; rs
  [ ! -e $AP ] && ! grep -q asm_policy tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh || { echo "unpatched reset failed"; fails=$((fails+1)); }
  bash $KD/T4POS/land_check.sh $OUT/C_pos_unpatched > $OUT/C_pos_unpatched.log 2>&1; git checkout -q -- rebuild tools
  ck "C patched T4POS passes step 1 (reaches step 1e)" "grep -q '^\[step 1e\]' $OUT/C_pos.log && ! grep -q 'CHAIN_STOP banned' $OUT/C_pos.log"
  echo "C patched T4POS last line: $(tail -1 $OUT/C_pos.log)"
  ck "C patched T4NEG stops at step 1, through asm_policy.py" "grep -q 'CHAIN_STOP banned text (asm_policy.py' $OUT/C_neg.log && grep -q 'banned text (row source' $OUT/C_neg.log && ! grep -q '^\[step 1e\]' $OUT/C_neg.log"
  ck "C unpatched T4POS stops at step 1 (the FINDINGS 2026-12-16 behaviour)" "grep -q 'CHAIN_STOP banned text' $OUT/C_pos_unpatched.log"
  rm -rf $KD/T4POS $KD/T4NEG
fi

git checkout -q -- rebuild tools; rm -f $AP; git clean -fdq -- rebuild/candidates/manual/pending/2026-12-15_plan3/T4POS rebuild/candidates/manual/pending/2026-12-15_plan3/T4NEG
if [ $fails = 0 ]; then echo TEST_N1_TOOLS4_OK; else echo "TEST_N1_TOOLS4_FAIL ($fails)"; exit 1; fi
