#!/bin/bash
# ship_to_a.sh KIT "commit subject" < log entry on stdin : copy a reviewed kit to agents/B/kits, log it, commit, push
set -e; S=/opt/fable_lane; cd /home/user/FableDecomp; . $S/sr/gitsafe.sh; sync_main; KD=rebuild/candidates/manual/naming/link_first/agents/B/kits
[ -e $KD/$1 ] && { echo "exists: $KD/$1"; exit 1; }; cp -r $S/codex_review/kits/$1 $KD/; diff -r $S/codex_review/kits/$1 $KD/$1 && echo copied; cat >> docs/journal/2026-11/COORDINATION_LOG.md
git add -f $KD/$1; git add docs/journal/2026-11/COORDINATION_LOG.md; git status --short | grep -vE "agents/B/kits/$1/|COORDINATION_LOG" || true
git commit -q -m "$2

Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01DmCq73urckuRBBgX9jt4K1"; push_b; git log origin/FullDecomp-B --oneline -1; echo "dirty $(git status --short | wc -l)"
