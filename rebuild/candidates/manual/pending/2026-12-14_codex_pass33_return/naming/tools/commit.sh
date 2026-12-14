#!/bin/bash
# commit.sh "<subject>" [scratch notes dir = naming subfolder name ...] : copies $S/naming/<g>/notes -> naming/<g> first; merge FullDecomp-B, commit only the naming notes folder, push (4 tries)
cd /home/user/FableDecomp; N=rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/naming
while [ -n "$(git status --porcelain --untracked-files=no | head -1)" ]; do sleep 15; done
SUBJ="$1"; shift; for g in "$@"; do rm -rf $N/$g; mkdir -p $N/$g; cp -r $S/naming/$g/notes/. $N/$g/; done; cp $S/naming/top/* $N/ 2>/dev/null; mkdir -p $N/tools; cp $S/naming/tools/*.py $S/naming/tools/*.sh $N/tools/
git fetch -q origin FullDecomp-B && git merge --no-edit -q FETCH_HEAD 2>&1 | tail -2
for k in 1 2 3 4 5 6; do [ -e .git/index.lock ] && sleep 5 || break; done
for k in 1 2 3 4 5 6 7 8; do git add $N && git commit -q -m "$SUBJ" -m "Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01QQZuPZz9HopDchJ6W4b1nu" -- $N; [ -z "$(git status --porcelain $N | head -1)" ] && break; sleep 6; done; git log --oneline -1
for i in 1 2 3 4; do git push -q -u origin FullDecomp 2>&1 | tail -1; git status -sb | head -1 | grep -q ahead || break; git pull -q --no-rebase --no-edit origin FullDecomp; sleep $((i*3)); done; git status -sb | head -1; git status --short $N | head -3
