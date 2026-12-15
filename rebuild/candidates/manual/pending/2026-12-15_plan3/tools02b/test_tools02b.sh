#!/bin/bash
# tools02b test: replay the respell_batch.py G2 gaps of PLAN3 kits S2_04 (S2_04-1 / -2) and S2_05 (S2_05-3) with the tools02 tool (the bug
# must show) and with patches/01 applied (it must not), then print TEST_TOOLS02B_OK.
#   test_tools02b.sh WT [OUT]
#     WT   a worktree of this repo with nothing changed under rebuild/ (checked out detached at each kit's gate commit; never the shared checkout)
#     OUT  scratch output dir (default $S/names3/tools02b_test; wiped)
# case S2_04 (at aa9d38b800, S2_04's landing parent): the binder 0x008853A0 respells its own self through a HAND line, plus the inline
#   C3DVector constructor (a pick-any COMDAT, HAND target `-`).
# case S2_05 (at e5983ed918, S2_05's gate commit): 0x008AD050 respells its self (kit line) and four of its own pick-any inlines (HAND lines,
#   target `-`, taken from S2_05's RENAME.tsv); 0x008A37B0 is a kit-line self of an rtti_identified address.
# Inputs come from the landed / committed kits (pending/2026-12-15_plan3/S2_04, S2_05): the plan3 kit lines of the owners, the staged
# sources, the HAND lines. Lane env: S set, wine env sourced here, the census cache $S/census/cache (read only).
set -o pipefail
: "${S:?set S}"; WT=$(cd "${1:?worktree}" && pwd); OUT=${2:-$S/names3/tools02b_test}
N=$(cd "$(dirname "$0")" && pwd); REPO=${REPO:-$(git -C "$N" rev-parse --show-toplevel)}
[ "$(realpath "$WT")" != /home/user/FableDecomp ] && [ "$WT" != "$REPO" ] || { echo "WT must be a separate worktree"; exit 2; }
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$WT W=$WT
P3=$REPO/rebuild/candidates/manual/pending/2026-12-15_plan3; KITS=$REPO/rebuild/candidates/manual/naming/plan3/kits
NB=tools/decomp_pipeline/linux_lane/lane_tools/naming_batch
cd "$WT" || exit 2
[ -z "$(git status --porcelain -- rebuild)" ] || { echo "worktree has changes under rebuild/"; exit 2; }
rm -rf "$OUT"; mkdir -p "$OUT"; fails=0
ck() { if eval "$2"; then echo "ok   $1"; else echo "FAIL $1"; bad=1; [ "$3" = self ] && selfbad=1; fi; }
build() {   # build CASE TOOLNAME TOOL KITDIR OWNERS...: prep, stage the kit's sources of OWNERS, build with $O/HAND.tsv; sets D
  local c=$1 nm=$2 tool=$3 kd=$4; shift 4; O=$OUT/$c; D=$O/$nm
  python3 "$tool" prep "$O/kit.tsv" "$D" > "$O/$nm.prep.log" 2>&1 || { echo "$c $nm: prep failed"; cat "$O/$nm.prep.log"; return 1; }
  local o p; for o in "$@"; do p=$(awk -F'\t' -v o=$o '$1 ~ o"\\.cpp$" {print $1}' $kd/FILES.tsv); cp "$kd/stage/$p" "$p"; done
  python3 "$tool" build "$O/kit.tsv" "$D" --hand "$O/HAND.tsv" --kit-id $c > "$O/$nm.build.log" 2>&1; local rc=$?
  git checkout -q -- rebuild
  echo "== $c $nm: $(tail -1 $O/$nm.build.log)"; [ $rc -eq 0 ] || { echo "$c $nm: build failed rc=$rc"; return 1; }; }
verdict() {   # verdict CASE NAME EXPECT KITDIR ADDRS-REGEX
  if [ $3 = bug ]; then [ $selfbad -eq 1 ] && echo "$1 $2: the bug is reproduced" || { echo "FAIL $1 $2: the bug did not show"; fails=$((fails+1)); }
  else
    local f d=0; for f in OWNERS SELF_SYMBOLS RENAMED TABLE_CHANGES EXPECTED_MOVES LEAFEQ; do
      diff <(grep -E "$5" $D/$f.tsv | cut -f1-4 | sort) <(grep -E "$5" $4/$f.tsv | cut -f1-4 | sort) > /dev/null || { echo "FAIL $f differs from the committed $1 kit"; d=1; }; done
    [ $d -eq 0 ] && echo "ok   OWNERS / SELF_SYMBOLS / RENAMED / TABLE_CHANGES / EXPECTED_MOVES / LEAFEQ equal the committed $1 kit's (hand-fixed there)" || bad=1
    [ $bad -eq 0 ] && echo "$1 $2: every check holds" || fails=$((fails+1))
  fi; }
patched() {   # the worktree's respell_batch.py with patches/01 applied, next to census_pairs.py (it imports it)
  rm -rf $OUT/patched; mkdir -p $OUT/patched; cp $NB/respell_batch.py $NB/census_pairs.py $OUT/patched/
  if ( cd $OUT/patched && sed -E 's#^(---|\+\+\+) [ab]/.*/respell_batch.py#\1 respell_batch.py#' $N/patches/01_respell_batch_hand_self.patch | patch -s -p0 --dry-run -R >/dev/null 2>&1 ); then
    echo "note: patch 01 is already applied in the worktree; the bug runs are skipped"; ALREADY=1
  else ( cd $OUT/patched && sed -E 's#^(---|\+\+\+) [ab]/.*/respell_batch.py#\1 respell_batch.py#' $N/patches/01_respell_batch_hand_self.patch | patch -s -p0 ) || { echo "patch 01 does not apply"; exit 2; }; ALREADY=0; fi; }

# ------------------------------------------------------------------ case S2_04: a HAND line for the owner's own self
c=S2_04; K=$P3/S2_04; O=$OUT/$c; mkdir -p $O; git checkout -q --detach aa9d38b800 || exit 2; patched
OLD='?SetRadialBlurParams@CEnvironmentSpellEffectInterface@@QAEXMJMJJJJ@Z'; NEW='?SetRadialBlurParams@CEnvironmentSpellEffectInterface@@QAEXMMMMMM_N@Z'
CALLNEW='?SetRadialBlurParams@CEnvironmentSpellEffectInterface@@QAEXABVC3DVector@@M0MMM_N@Z'
awk -F'\t' '/^#/ {next} !h {print; h=1; next} $7=="008853a0"' $KITS/S2_04.tsv > $O/kit.tsv
[ "$(wc -l < $O/kit.tsv)" -eq 2 ] || { echo "S2_04 kit line for 008853a0 not found"; exit 2; }
printf 'owner\told\tnew\ttarget\n008853a0\t%s\t%s\t008853a0\n008853a0\t??0C3DVector_008853a0@@QAE@MMM@Z\t??0C3DVector@@QAE@MMM@Z\t-\n' "$OLD" "$NEW" > $O/HAND.tsv
for run in tools02:$WT/$NB/respell_batch.py:bug patched:$OUT/patched/respell_batch.py:fixed; do
  IFS=: read nm tool expect <<< "$run"; [ $nm = tools02 ] && [ $ALREADY = 1 ] && continue; bad=0; selfbad=0
  build $c $nm $tool $K 008853a0 || { fails=$((fails+1)); continue; }
  ck "the row is proven"                                 "grep -qx 008853a0 $D/rows.txt"
  ck "OWNERS.tsv carries the new self leaf"              "grep -qP '^008853a0\t\Q$NEW\E$' $D/OWNERS.tsv" self
  ck "SELF_SYMBOLS.tsv has the self"                     "grep -qP '^008853a0\t\Q$NEW\E\tRELOCATION_MATCH' $D/SELF_SYMBOLS.tsv" self
  ck "RENAMED.tsv has the old self"                      "grep -qP '^\Q$OLD\E\t008853a0$' $D/RENAMED.tsv" self
  ck "no table line with a non-address target"           "! awk -F'\t' 'NR>1 && \$3 !~ /^[0-9a-f]{8}\$/' $D/TABLE_CHANGES.tsv | grep -q ." self
  ck "table: the callee's PDB spelling added at 00885070" "grep -qP '^add\t\Q$CALLNEW\E\t00885070\t' $D/TABLE_CHANGES.tsv"
  ck "table: the self's PDB spelling added at 008853a0"  "grep -qP '^add\t\Q$NEW\E\t008853a0\t' $D/TABLE_CHANGES.tsv"
  ck "EXPECTED_MOVES predicts 008853a0 -> agree_pdb"     "grep -qP '^008853a0\tagree_unverified\tagree_pdb$' $D/EXPECTED_MOVES.tsv" self
  ck "EXPECTED_MOVES predicts 00885070 -> agree_pdb"     "grep -qP '^00885070\tsplit_fixable\tagree_pdb$' $D/EXPECTED_MOVES.tsv"
  ck "the tracker check matches the prediction"          "grep -q 'tracker check: matches' $O/$nm.build.log && [ \$(wc -l < $D/FINDINGS.tsv) -eq 1 ]" self
  ck "RENAME.tsv: the constructor line is map only"      "grep -qP '^\Q??0C3DVector_008853a0@@QAE@MMM@Z\E\t.*map only' $D/RENAME.tsv" self
  verdict $c $nm $expect $K '008853a0|00885070'
done

# ------------------------------------------------------------------ case S2_05: HAND lines (target `-`) for the row's own pick-any inlines
c=S2_05; K=$P3/S2_05; O=$OUT/$c; mkdir -p $O; git checkout -q --detach e5983ed918 || exit 2; patched
awk -F'\t' 'FNR==1 {f=0} /^#/ {next} !f {f=1; if (!h) print; h=1; next} $1=="008ad050" || $1=="008a37b0"' $KITS/S2_05.tsv $KITS/S2_06.tsv > $O/kit.tsv   # kit S2_05 covers PLAN3 S2_05 + S2_06
[ "$(wc -l < $O/kit.tsv)" -eq 3 ] || { echo "S2_05 kit lines for 008ad050 / 008a37b0 not found"; exit 2; }
{ printf 'owner\told\tnew\ttarget\n'; awk -F'\t' '$3=="008ad050" && $4 ~ /pick-any inline/ {print "008ad050\t"$1"\t"$2"\t-"}' $K/RENAME.tsv; } > $O/HAND.tsv
[ "$(wc -l < $O/HAND.tsv)" -eq 5 ] || { echo "S2_05 inline lines not found"; exit 2; }
for run in tools02:$WT/$NB/respell_batch.py:bug patched:$OUT/patched/respell_batch.py:fixed; do
  IFS=: read nm tool expect <<< "$run"; [ $nm = tools02 ] && [ $ALREADY = 1 ] && continue; bad=0; selfbad=0
  build $c $nm $tool $K 008ad050 008a37b0 || { fails=$((fails+1)); continue; }
  ck "both rows are proven"                              "grep -qx 008ad050 $D/rows.txt && grep -qx 008a37b0 $D/rows.txt"
  ck "no table line with a non-address target"           "! awk -F'\t' 'NR>1 && \$3 !~ /^[0-9a-f]{8}\$/' $D/TABLE_CHANGES.tsv | grep -q ." self
  ck "RENAME.tsv: the four inline lines are map only"    "[ \$(grep -cP '^[^\t]*\t[^\t]*\t008ad050\t.*map only' $D/RENAME.tsv) -eq 4 ]" self
  ck "EXPECTED_MOVES predicts 008a37b0 rtti_identified -> agree_pdb" "grep -qP '^008a37b0\trtti_identified\tagree_pdb$' $D/EXPECTED_MOVES.tsv" self
  ck "EXPECTED_MOVES predicts 008ad050 split_fixable -> agree_pdb"   "grep -qP '^008ad050\tsplit_fixable\tagree_pdb$' $D/EXPECTED_MOVES.tsv"
  ck "the tracker check matches the prediction"          "grep -q 'tracker check: matches' $O/$nm.build.log && [ \$(wc -l < $D/FINDINGS.tsv) -eq 1 ]" self
  verdict $c $nm $expect $K '008ad050|008a37b0'
done
git checkout -q --detach aa9d38b800
[ $fails = 0 ] && echo TEST_TOOLS02B_OK || { echo "TEST_TOOLS02B_FAIL $fails"; exit 1; }
