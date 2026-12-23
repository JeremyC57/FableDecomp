#!/bin/bash
# merge_c.sh : account A's side of the account C hand-off (owner, 2026-12-23; agents/C/README.md).
# Run in A's commit worktree (a clean checkout of FullDecomp). It
#   1. fetches origin/FullDecomp-C and lists the paths C changed since the merge base;
#   2. refuses the merge if C touched anything outside the allowlist (C produces kits only; A's queue lands them);
#   3. merges C (merge commit; the two append-only coordination files use the union driver from .gitattributes);
#   4. lists the kit folders under agents/C/kits that SHIPPED.tsv does not record yet, ready for ship.sh.
# It never pushes and never lands anything. Usage: merge_c.sh [--dry]
set -e
DRY=${1:-}
git diff --quiet && git diff --cached --quiet || { echo "REFUSED: worktree not clean"; exit 2; }
git fetch -q origin FullDecomp-C
B=FETCH_HEAD
BASE=$(git merge-base HEAD $B)
# what the merge itself would change in A's tree (2026-12-23). A diff from the merge base names A's own files after merges in both directions, because there is more than one merge base then.
# C's own commits are read too, so a change that C made and took back, or one that A has as well, is still named.
MT=$(git merge-tree --write-tree HEAD $B | head -1) || true
[[ "$MT" =~ ^[0-9a-f]{40}$ ]] || { echo "REFUSED: git merge-tree gave no tree"; exit 3; }
CHANGED=$({ git diff --name-only HEAD $MT; git log --no-merges --format= --name-only HEAD..$B; git log --merges --cc --format= --name-only HEAD..$B; } | sort -u)
ALLOW='^(rebuild/candidates/manual/naming/link_first/agents/C/|rebuild/candidates/manual/COORDINATION_CLAIMS\.tsv$|docs/journal/2026-11/COORDINATION_LOG\.md$)'
BAD=$(echo "$CHANGED" | grep -v '^$' | grep -Ev "$ALLOW" || true)
if [ -n "$BAD" ]; then
  echo "REFUSED: FullDecomp-C changed paths outside the allowlist (agents/C/README.md):"; echo "$BAD" | head -50
  echo "Do not merge. Write an A->C line in docs/journal/2026-11/COORDINATION_LOG.md naming them."; exit 3
fi
echo "FullDecomp-C changes since $(git rev-parse --short $BASE): $(echo "$CHANGED" | grep -c . || true) paths, all inside the allowlist"
[ "$DRY" = "--dry" ] && exit 0
git merge --no-edit $B
K=rebuild/candidates/manual/naming/link_first/agents/C
for d in $K/kits/*/; do
  [ -d "$d" ] || continue; n=$(basename $d)
  grep -q "^$n	" $K/SHIPPED.tsv 2>/dev/null && continue
  G=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit
  if ! cmp -s $d/land_check.sh $G/land_check.stub.sh && ! cmp -s $d/land_check.sh $G/land_check.sh; then
    echo "NEW KIT $n: land_check.sh is not A's stub: send back (never set ALLOW_KIT_FORK for a C kit)"; continue; fi
  grep -q "_GATES_PASS" $d/logs/land_check.log 2>/dev/null && echo "NEW KIT $n (GATES_PASS on C)" || echo "NEW KIT $n (no GATES_PASS line: send back)"
done
echo "C's GATES_PASS is C's claim only: land_followon.sh re-runs the kit's land_check.sh in A's shared tree at A's HEAD, which is the retail proof."
echo "Next, per kit: copy $K/kits/<KIT> to \$S/codex_review/kits/<KIT>, run ship.sh (its freshness and ship checks apply as to A's kits),"
echo "record the queue commit in $K/SHIPPED.tsv, and after the batch lands run a census refresh and post the grade counts in the log."
