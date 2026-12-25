#!/bin/bash
# bookcommit.sh KIT: a detached commit on origin/FullDecomp-C that holds only the lines of k/KIT/kitfiles/NOHOME_BOOK.tsv in rebuild/oracles/nohome_copies.tsv (main's leave of 25 Dec for C_LISTBASE_1 ONLY; ask for each kit); prints BASE and DROP
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; cd $W || exit 1; O=$(git rev-parse origin/FullDecomp-C); D=$L/pm/bk_$N; F=rebuild/oracles/nohome_copies.tsv
{ git show $O:$F; tail -n +2 $L/k/$N/kitfiles/NOHOME_BOOK.tsv; } > $D
export GIT_INDEX_FILE=$L/pm/bk_$N.idx; git read-tree $O; h=$(git hash-object -w $D); m=$(git ls-files -s $F | cut -d' ' -f1); git update-index --cacheinfo $m,$h,$F; t=$(git write-tree); unset GIT_INDEX_FILE
c=$(printf 'tools: the no-home booking for the build of %s (local, never pushed)\n\nCo-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>\nClaude-Session: https://claude.ai/code/session_011aNt1Zsou47mBorH99JJjo\n' $N | git commit-tree $t -p $O); git diff $O $c; echo "BASE=$c DROP=$O"
