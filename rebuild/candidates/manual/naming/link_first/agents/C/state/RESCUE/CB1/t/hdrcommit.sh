#!/bin/bash
# hdrcommit.sh KIT HEADER...: a detached commit on origin/FullDecomp-C that holds only the kit's new headers (texts from blt); no worktree touched, no branch, never pushed; prints BASE and DROP
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; shift; cd $W || exit 1; R=${HROOT:?}; O=$(git rev-parse ${BASEREF:-origin/FullDecomp-C})
export GIT_INDEX_FILE=$L/pm/hc_$N.idx; git read-tree $O; for f in "$@"; do git cat-file -e $O:$f 2>/dev/null && { echo "NOT NEW $f"; exit 1; }; h=$(git hash-object -w $R/${f#rebuild/include/}); git update-index --add --cacheinfo 100644,$h,$f; done; t=$(git write-tree); rm -f $GIT_INDEX_FILE; unset GIT_INDEX_FILE
c=$(printf 'tools: new header for the build of %s (local, never pushed)\n\nCo-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>\nClaude-Session: https://claude.ai/code/session_011aNt1Zsou47mBorH99JJjo\n' $N | git commit-tree $t -p $O); git diff --stat $O $c 1>&2; echo "BASE=$c DROP=$O"
