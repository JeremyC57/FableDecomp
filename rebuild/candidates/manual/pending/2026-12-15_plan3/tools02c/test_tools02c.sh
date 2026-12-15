#!/bin/bash
# tools02c test: replay PLAN3 kit S1_SW1's self respell of 0x004E55F1 CHeroSuitDef::Transfer (finding S1_SW1-1) with the applied
# respell_batch.py (the full old `// Leaf:` line stays and the tracker check misses the move) and with patches/01 applied (the Leaf line takes
# the new self, the tracker check matches, FILES.tsv column 4 is the kit-relative stage/<path>), then print TEST_TOOLS02C_OK.
#   test_tools02c.sh WT [OUT]
#     WT   a worktree of this repo with nothing changed under rebuild/ (checked out detached at 88793e2a2f, where 0x004E55F1 is still at HEAD
#          spelling and tools02b is applied; never the shared checkout)
#     OUT  scratch output dir (default $S/names3/tools02c_test; wiped)
# Input: the agent edit of S1_SW1 (its staged source) with the old Leaf line put back, as the agent's hand edit left it before the S1_SW1
# hand fix. Lane env: S set, wine env sourced here, the census cache $S/census/cache (read only).
set -o pipefail
: "${S:?set S}"; WT=$(cd "${1:?worktree}" && pwd); OUT=${2:-$S/names3/tools02c_test}
N=$(cd "$(dirname "$0")" && pwd); REPO=${REPO:-$(git -C "$N" rev-parse --show-toplevel)}
[ "$(realpath "$WT")" != /home/user/FableDecomp ] && [ "$WT" != "$REPO" ] || { echo "WT must be a separate worktree"; exit 2; }
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$WT W=$WT
NB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch
K=$REPO/rebuild/candidates/manual/pending/2026-12-15_plan3/S1_SW1
SRC=rebuild/src/compiled/00/4e/CHeroSuitDef_Transfer_004e55f1.cpp
OLD='?Transfer@CHeroSuitDef@@QAEXPAVCPersistContext@@@Z'; NEW='?Transfer@CHeroSuitDef@@UAEXAAVCPersistContext@@@Z'
cd "$WT" || exit 2
[ -z "$(git status --porcelain -- rebuild)" ] || { echo "worktree has changes under rebuild/"; exit 2; }
git checkout -q --detach 88793e2a2f || exit 2
rm -rf "$OUT"; mkdir -p "$OUT/patched"
awk -F'\t' 'FNR==1 {f=0} /^#/ {next} !f {f=1; if (!h) print; h=1; next} $1=="004e55f1" && $7=="004e55f1"' $REPO/rebuild/candidates/manual/naming/plan3/kits/S1_11.tsv > $OUT/kit.tsv
[ "$(wc -l < $OUT/kit.tsv)" -eq 2 ] || { echo "kit line for 004e55f1 not found"; exit 2; }
sed "1s/^\/\/ Leaf: .*/\/\/ Leaf: $(printf '%s' "$OLD" | sed 's/[?@]/\\&/g')/" $K/stage/$SRC > $OUT/agent_edit.cpp
head -1 $OUT/agent_edit.cpp | grep -qF "$OLD" || { echo "could not rebuild the agent edit"; exit 2; }
cp $NB/respell_batch.py $NB/census_pairs.py $OUT/patched/
if ( cd $OUT/patched && sed -E 's#^(---|\+\+\+) [ab]/.*/respell_batch.py#\1 respell_batch.py#' $N/patches/01_respell_batch_self_leaf_files.patch | patch -s -p0 --dry-run -R >/dev/null 2>&1 ); then
  echo "note: patch 01 is already applied in the worktree; the bug run is skipped"; ALREADY=1
else ( cd $OUT/patched && sed -E 's#^(---|\+\+\+) [ab]/.*/respell_batch.py#\1 respell_batch.py#' $N/patches/01_respell_batch_self_leaf_files.patch | patch -s -p0 ) || { echo "patch 01 does not apply"; exit 2; }; ALREADY=0; fi
fails=0
for run in applied:$WT/$NB/respell_batch.py:bug patched:$OUT/patched/respell_batch.py:fixed; do
  IFS=: read nm tool expect <<< "$run"; [ $nm = applied ] && [ $ALREADY = 1 ] && continue
  D=$OUT/$nm; bad=0
  python3 "$tool" prep $OUT/kit.tsv $D > $OUT/$nm.prep.log 2>&1 || { echo "$nm prep failed"; fails=$((fails+1)); continue; }
  cp $OUT/agent_edit.cpp $SRC
  python3 "$tool" build $OUT/kit.tsv $D --kit-id S1_SW1 > $OUT/$nm.build.log 2>&1; rc=$?
  git checkout -q -- rebuild
  echo "== $nm: $(tail -1 $OUT/$nm.build.log)"; [ $rc -eq 0 ] || { echo "$nm build failed"; fails=$((fails+1)); continue; }
  ck() { if eval "$2"; then echo "ok   $1"; else echo "FAIL $1"; bad=1; fi; }
  ck "the row is proven"                             "grep -qx 004e55f1 $D/rows.txt"
  ck "the staged Leaf line is the new self"          "head -1 $D/stage/$SRC | grep -qxF '// Leaf: $NEW'"
  ck "EXPECTED_MOVES predicts rtti_identified -> agree_pdb" "grep -qP '^004e55f1\trtti_identified\tagree_pdb$' $D/EXPECTED_MOVES.tsv"
  ck "the tracker check matches the prediction"      "grep -q 'tracker check: matches' $OUT/$nm.build.log"
  ck "FILES.tsv column 4 is stage/<path>"            "awk -F'\t' 'NR>1' $D/FILES.tsv | cut -f1,4 | awk -F'\t' '\$2 != \"stage/\" \$1 {e=1} END {exit e}'"
  ck "the staged source equals S1_SW1's"             "cmp -s $D/stage/$SRC $K/stage/$SRC"
  if [ $expect = bug ]; then [ $bad = 1 ] && echo "$nm: the S1_SW1-1 gap is reproduced" || { echo "FAIL $nm: the gap did not show"; fails=$((fails+1)); }
  else [ $bad = 0 ] && echo "$nm: every check holds" || fails=$((fails+1)); fi
done
[ $fails = 0 ] && echo TEST_TOOLS02C_OK || { echo "TEST_TOOLS02C_FAIL $fails"; exit 1; }
