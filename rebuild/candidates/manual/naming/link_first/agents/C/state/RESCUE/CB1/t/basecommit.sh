#!/bin/bash
# basecommit.sh TREE KIT: the working tree that KIT's full gate left behind (the kit applied) as a detached commit on the tree's HEAD: local, never pushed, no branch, the tree and its index stay as they are; prints BASEREF.
# Everything the gate changed goes in, but for the mirrored kit folder. Main, 26 Dec: a kit that needs one that has not landed is built on such a commit.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; T=${1:?}; N=${2:?}; cd $T || exit 1; P=$(git rev-parse HEAD); export GIT_INDEX_FILE=$L/pm/base_$N.idx; git read-tree $P
git add -A -- . ':!rebuild/candidates/manual/naming/link_first/agents'; t=$(git write-tree)
c=$(printf 'tools: %s applied as its gate left it, base for later kits (local, never pushed)\n\nCo-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>\nClaude-Session: https://claude.ai/code/session_011aNt1Zsou47mBorH99JJjo\n' $N | git commit-tree $t -p $P)
git diff --stat=160 $P $c | sed 's/|.*//' | awk -F/ '{print ($1=="rebuild" && NF>2)?$1"/"$2:$0}' | sort | uniq -c | head -30; echo "BASEREF=$c"
rm -f "$L/pm/base_$N.idx"   # this script's own index file (main, 28 Dec); the commit holds everything
