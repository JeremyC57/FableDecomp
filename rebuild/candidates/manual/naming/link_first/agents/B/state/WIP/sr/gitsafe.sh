# gitsafe.sh : sourced by claim.sh and ship_to_a.sh. One git job at a time in main's repository, a merge that really finished, and a tree check before each push
export GIT_OPTIONAL_LOCKS=0
exec 8>/opt/fable_lane/sr/.repo.lock; flock 8
die(){ echo "GITSAFE STOP: $*"; exit 9; }
sync_main(){ for i in 1 2 3 4 5 6 7 8; do [ -e .git/index.lock ] || break; sleep 3; done; [ -e .git/index.lock ] && die "index.lock is held"
  [ -e .git/MERGE_HEAD ] && die "an unfinished merge is there"; [ -z "$(git status --porcelain --untracked-files=no)" ] || die "tracked files changed before the merge"
  git fetch -q origin FullDecomp || die fetch; git merge -q --no-edit FETCH_HEAD >/dev/null || die "merge failed"; [ -e .git/MERGE_HEAD ] && die "merge not finished"; tree_ok; }
tree_ok(){ # everything that differs from FullDecomp must lie in B's own paths
  local x; x=$(git diff --name-only "$(git merge-base HEAD origin/FullDecomp)" HEAD | grep -vE '^rebuild/candidates/manual/naming/link_first/agents/B/|^rebuild/candidates/manual/COORDINATION_CLAIMS.tsv$|^docs/journal/20[0-9-]+/COORDINATION_LOG.md$' | head -3); [ -z "$x" ] || die "files outside B's paths differ from FullDecomp: $x"
  x=$(git diff --numstat "$(git merge-base HEAD origin/FullDecomp)" HEAD -- rebuild/candidates/manual/COORDINATION_CLAIMS.tsv docs/journal | awk '$2>0'); [ -z "$x" ] || die "lines removed from a shared log: $x"; }
push_b(){ [ -e .git/MERGE_HEAD ] && die "merge not finished"; tree_ok; git push -q origin FullDecomp-B || die push; }
