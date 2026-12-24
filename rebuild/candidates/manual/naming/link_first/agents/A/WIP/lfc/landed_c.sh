#!/bin/bash
# landed_c.sh KIT HASH : record a landed kit of C (SHIPPED.tsv + log), commit, push
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/wt_coord || exit 1
T=rebuild/candidates/manual/naming/link_first/agents/C/SHIPPED.tsv; git fetch -q; git merge -q --no-edit origin/FullDecomp
sed -i -E "/^$1\t/s/queued\$/landed $2/" $T; grep -c "^$1.*landed $2" $T
printf "\n## $(date -u +%F) A: $1 has landed ($2) (A->C)\n\nA->C: all steps green.${3:+ $3}\n" >> docs/journal/2026-11/COORDINATION_LOG.md
git add -A docs rebuild; git commit -qm "docs: $1 landed

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01QQZuPZz9HopDchJ6W4b1nu"
for i in 1 2 3; do git fetch -q; git merge -q --no-edit origin/FullDecomp; git push -q origin HEAD:FullDecomp && break; done; git status -sb | head -2; tail -1 $S/landq.log
