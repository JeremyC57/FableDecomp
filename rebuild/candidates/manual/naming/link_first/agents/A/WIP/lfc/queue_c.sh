#!/bin/bash
# queue_c.sh KIT "log text" : ship one reviewed kit of C, record and push (the overrides of ship.sh stay with the caller)
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/wt_coord || exit 1; k=$1
[ -z "$(git status --short)" ] || { echo "NOT CLEAN"; exit 1; }
bash $S/lfc/ship_c.sh $k 2>&1 | grep -E "REFUSED|STOP|body" | cut -c1-120; echo "in queue: $(grep -c "^$k" $S/landq.txt)"
if git log -1 --format=%s | grep -q "queue $k" && grep -q "^$k" $S/landq.txt; then Q=$(git log -1 --format=%h)
 printf "$k\t$Q\tqueued\n" >> rebuild/candidates/manual/naming/link_first/agents/C/SHIPPED.tsv; printf "\n## $(date -u +%F) A: $k is queued ($Q) (A->C)\n\nA->C: $2\n" >> docs/journal/2026-11/COORDINATION_LOG.md
 git add -A docs rebuild; git commit -qm "docs: $k queued

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01QQZuPZz9HopDchJ6W4b1nu"; else echo "NOT QUEUED $k"; fi
