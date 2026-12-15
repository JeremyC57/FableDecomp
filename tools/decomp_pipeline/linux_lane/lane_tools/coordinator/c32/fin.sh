# fin.sh "SUBJECT" "BODY": after an in-place landing (or any landing whose records are written): data_vas, dashboard, multi-target == ${MULTI:-44},
# MULTI baseline 44 since N1_IDA (2026-12-15): its 2 reloc_bindings deletes leave IsPlayerExtendedLineOfSight bound at one address. Lower it when a kit's step 3 shows "before N after N-k new []".
# commit rebuild/ docs/ tools/ README.md, merge origin/FullDecomp-B, push FullDecomp. Env: S (required).
set -u
: "${S:?set S}"; C=$(cd "$(dirname "$0")" && pwd); cd "$(git -C "$C" rev-parse --show-toplevel)"; source $S/wine/env.sh >/dev/null 2>&1
stop() { echo "CHAIN_STOP $*"; exit 1; }
big=$(git status --porcelain --untracked-files=all | awk '$1=="??"{print $2}' | xargs -r -I{} find {} -size +400k 2>/dev/null); [ -z "$big" ] || stop "new file over 400k: $big"
python3 tools/decomp_pipeline/crawl/build_data_vas.py "$FABLE_EXE" --out rebuild/oracles/data_vas.tsv 2>&1 | tail -1
(timeout 900 python3 tools/write_decomp_dashboard.py && timeout 300 python3 tools/update_readme_progress.py) 2>&1 | tail -1
m=$(python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/bindings_multi_check.py rebuild/oracles/reloc_bindings.tsv | head -1); echo "multi $m"; [ "$m" = "${MULTI:-44}" ] || stop multi
# another agent's git call can hold .git/index.lock for a moment: wait for it (up to 2 min) before each git step that takes the lock
waitlock() { for i in $(seq 1 60); do [ -e .git/index.lock ] || return 0; sleep 2; done; return 1; }
waitlock || stop "index.lock held for 2 min"
git add -A rebuild docs tools README.md && waitlock && git commit -q -F - <<EOM || stop commit
$1

$2

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>
Claude-Session: ${CLAUDE_SESSION_URL:?set CLAUDE_SESSION_URL to the session link}
EOM
git fetch -q origin FullDecomp-B && git merge --no-edit FETCH_HEAD 2>&1 | tail -1; python3 $C/mergefix.py || stop "merge conflict"
# a push rejected because an agent pushed a kit commit meanwhile: merge origin/FullDecomp (a merge commit, never a rebase) and retry
for i in 1 2 3 4; do git push -q -u origin FullDecomp && break; sleep $((i*5)); git fetch -q origin FullDecomp && git merge -q --no-edit FETCH_HEAD 2>&1 | tail -1; python3 $C/mergefix.py || stop "merge conflict with origin/FullDecomp"; done
git push -q -u origin FullDecomp 2>/dev/null   # the last merge in the loop is otherwise never pushed
git fetch -q origin FullDecomp; [ -z "$(git log --oneline origin/FullDecomp..HEAD 2>/dev/null)" ] || stop "push failed: HEAD is not on origin/FullDecomp"
git log --oneline | head -1; echo FIN_OK
