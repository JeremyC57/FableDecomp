# fin.sh "SUBJECT" "BODY": after an in-place landing (or any landing whose records are written): data_vas, dashboard, multi-target not above HEAD (or == $MULTI),
# commit rebuild/ docs/ tools/ README.md, merge origin/FullDecomp-B, push FullDecomp. Env: S (required).
set -u
# LAND_BRANCH / LAND_REF / CLAUDE_COAUTHOR (2026-12-24, account C runs the queue while A rests): the branch that is landed on, the refspec that is pushed
# (a queue in a worktree of its own pushes HEAD:<branch>), the co-author line. Without them everything is as before: FullDecomp.
LB=${LAND_BRANCH:-FullDecomp}; LREF=${LAND_REF:-$LB}
: "${S:?set S}"; C=$(cd "$(dirname "$0")" && pwd); cd "$(git -C "$C" rev-parse --show-toplevel)"; source $S/wine/env.sh >/dev/null 2>&1
stop() { echo "CHAIN_STOP $*"; exit 1; }
big=$(git status --porcelain --untracked-files=all | awk '$1=="??"{print $2}' | xargs -r -I{} find {} -size +400k 2>/dev/null); [ -z "$big" ] || stop "new file over 400k: $big"
python3 tools/decomp_pipeline/crawl/build_data_vas.py "$FABLE_EXE" --out rebuild/oracles/data_vas.tsv 2>&1 | tail -1
(timeout 900 python3 tools/write_decomp_dashboard.py && timeout 300 python3 tools/update_readme_progress.py) 2>&1 | tail -1
# multi-target must not rise above HEAD's count (advisor, 2026-12-15): an identity kit that deletes a two-address binding lowers it, and an
# exact baseline stopped N1_IDA's landing; MULTI, when set, still pins an exact value
mc=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/bindings_multi_check.py
m=$(python3 $mc rebuild/oracles/reloc_bindings.tsv | head -1); hm=$(git show HEAD:rebuild/oracles/reloc_bindings.tsv > $S/.fin_head_rb.tsv && python3 $mc $S/.fin_head_rb.tsv | head -1); echo "multi $m (HEAD $hm)"
if [ -n "${MULTI:-}" ]; then [ "$m" = "$MULTI" ] || stop multi; else [ -n "$hm" ] && [ "$m" -le "$hm" ] || stop "multi rose: $hm -> $m"; fi
# another agent's git call can hold .git/index.lock for a moment: wait for it (up to 2 min) before each git step that takes the lock
waitlock() { for i in $(seq 1 60); do [ -e .git/index.lock ] || return 0; sleep 2; done; return 1; }
waitlock || stop "index.lock held for 2 min"
# a call that takes the lock between waitlock and the commit made one landing stop after all its gates (2026-12-26): try three times; a commit that fails
# for another reason fails three times and stops as before
lockretry() { for i in 1 2 3; do waitlock && "$@" && return 0; sleep 3; done; return 1; }
MSGF=$(mktemp "$S/.fin_msg.XXXXXX"); cat > "$MSGF" <<EOM
$1

$2

Co-Authored-By: ${CLAUDE_COAUTHOR:-Claude Code <noreply@anthropic.com>}
Claude-Session: ${CLAUDE_SESSION_URL:?set CLAUDE_SESSION_URL to the session link}
EOM
lockretry git add -A rebuild docs tools README.md && lockretry git commit -q -F "$MSGF" || { rm -f "$MSGF"; stop commit; }
rm -f "$MSGF"
# FullDecomp-B is merged only when every path the merge would change is inside account B's allowlist (owner hand-off 2026-12-20,
# agents/B/README.md; same rule as link_first/coordinator/merge_b.sh). A trial merge (--no-commit) is checked against HEAD, so A commits
# that B already merged never read as B's; on a path outside the allowlist the merge is aborted and the refusal logged, never forced.
BALLOW='^(rebuild/candidates/manual/naming/link_first/agents/B/|rebuild/candidates/manual/COORDINATION_CLAIMS\.tsv$|docs/journal/2026-11/COORDINATION_LOG\.md$)'
git fetch -q origin $LB && git merge -q --no-edit FETCH_HEAD 2>&1 | tail -1; python3 $C/mergefix.py >/dev/null || stop "merge conflict with origin/$LB"   # A's own new commits first, so they never read as B's
if git fetch -q origin FullDecomp-B; then
  git merge -q --no-commit --no-ff FETCH_HEAD >/dev/null 2>&1
  if git rev-parse -q --verify MERGE_HEAD >/dev/null; then
    BBAD=$( { git diff --cached --name-only HEAD; git diff --name-only --diff-filter=U; } | sort -u | grep -Ev "$BALLOW" | head -20)
    if [ -n "$BBAD" ]; then lockretry git merge --abort; ! git rev-parse -q --verify MERGE_HEAD >/dev/null || stop "the refused trial merge of FullDecomp-B could not be undone"   # 2026-12-27: another git command held index.lock, the refused merge stayed in the tree
      echo "B_MERGE_REFUSED: merging FullDecomp-B would change paths outside the allowlist:"; echo "$BBAD"
      echo "$(date -u +%FT%T) $(git rev-parse --short FETCH_HEAD) $(echo $BBAD)" >> ${S:?}/b_merge_refused.txt
    else git commit -q --no-edit; python3 $C/mergefix.py || stop "merge conflict"; fi
  fi
fi
# a push rejected because an agent pushed a kit commit meanwhile: merge origin/FullDecomp (a merge commit, never a rebase) and retry
for i in 1 2 3 4; do git push -q -u origin $LREF && break; sleep $((i*5)); git fetch -q origin $LB && git merge -q --no-edit FETCH_HEAD 2>&1 | tail -1; python3 $C/mergefix.py || stop "merge conflict with origin/$LB"; done
git push -q -u origin $LREF 2>/dev/null   # the last merge in the loop is otherwise never pushed
git fetch -q origin $LB; [ -z "$(git log --oneline origin/$LB..HEAD 2>/dev/null)" ] || stop "push failed: HEAD is not on origin/$LB"
git log --oneline | head -1; echo FIN_OK
