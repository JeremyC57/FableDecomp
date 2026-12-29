#!/bin/bash
# szpost.sh KIT HASH : after a size kit has landed: claims, sync, census, f.py
export PYTHONDONTWRITEBYTECODE=1 S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/wt_coord; bash $S/lfc/sync.sh 2>&1 | tail -1
printf '2026-12-29\tA\t%s\tnaming\tdone\tlanded with %s (%s)\n' "$(tr -s ' \n' '\n' < $S/codex_review/kits/$1/rows.txt | grep -E '^[0-9a-f]{8}$' | sed 's/^/0x/' | paste -sd' ')" $1 $2 >> rebuild/candidates/manual/COORDINATION_CLAIMS.tsv
git commit -qam "docs: $1 has landed

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01QQZuPZz9HopDchJ6W4b1nu"; bash $S/lfc/sync.sh 2>&1 | tail -1; LIM=100 bash $S/lfc/census_rows.sh $S/codex_review/kits/$1 2>&1 | head -2 | cut -c1-160; python3 $S/oc/fsym/f.py | head -2; git status --short | head -2; echo post end
