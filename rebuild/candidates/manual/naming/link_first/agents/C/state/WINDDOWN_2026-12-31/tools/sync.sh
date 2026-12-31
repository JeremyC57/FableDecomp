#!/bin/bash
# sync.sh : merges origin/FullDecomp into FullDecomp-C (wt_coord), pushes, prints A's new log lines and the landings
S=/tmp/claude-0/s/912842151751/scratchpad; cd $S/wt_coord; git fetch -q origin FullDecomp FullDecomp-C; git merge -q --ff-only origin/FullDecomp-C 2>/dev/null; [ -z "$(git status --porcelain)" ] || { echo "wt_coord not clean"; git status --porcelain | head -5; exit 1; }
O=$(git merge-base HEAD origin/FullDecomp); git log --format='%h %ci %s' $O..origin/FullDecomp --first-parent | cut -c1-130
git diff $O origin/FullDecomp -- docs/journal/2026-11/COORDINATION_LOG.md | grep '^+' | cut -c2-2200
git merge -q --no-edit origin/FullDecomp 2>&1 | grep -v Updating | tail -3; git push -q origin HEAD:FullDecomp-C; git fetch -q origin FullDecomp-C; git merge-base --is-ancestor origin/FullDecomp origin/FullDecomp-C && echo "merged: $(git log -1 --format=%h origin/FullDecomp-C)"
