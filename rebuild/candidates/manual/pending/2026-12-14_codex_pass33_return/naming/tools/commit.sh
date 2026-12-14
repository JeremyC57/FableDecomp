#!/bin/bash
# commit.sh "<subject>" : merge FullDecomp-B, commit only the naming notes folder, push (4 tries)
cd /home/user/FableDecomp; N=rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/naming
git fetch -q origin FullDecomp-B && git merge --no-edit -q FETCH_HEAD 2>&1 | tail -2
git add $N && git commit -q -m "$1" -m "Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01QQZuPZz9HopDchJ6W4b1nu" -- $N && git log --oneline -1
for i in 1 2 3 4; do git push -q -u origin FullDecomp 2>&1 | tail -2 && { git status -sb | head -1; break; }; git pull -q --no-rebase --no-edit origin FullDecomp; sleep $((i*3)); done
