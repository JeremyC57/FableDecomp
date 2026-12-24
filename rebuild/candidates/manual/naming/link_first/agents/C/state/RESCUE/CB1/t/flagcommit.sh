#!/bin/bash
# flagcommit.sh KIT: a detached commit on origin/FullDecomp-C that holds only the CompilerFlags lines of k/KIT.spec.tsv (no worktree is touched, no branch, never pushed); prints BASE and DROP
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; cd $L/headtree || exit 1; O=$(git rev-parse origin/FullDecomp-C); D=$L/v12/fc_$N; rm -rf "${L:?}/v12/fc_$N"; mkdir -p $D/rebuild
git show $O:rebuild/build_candidates.ps1 > $D/rebuild/build_candidates.ps1; ( cd $D; W=$D python3 $L/t/setflags.py $L/k/$N.spec.tsv ) || exit 1
export GIT_INDEX_FILE=$L/pm/fc_$N.idx; git read-tree $O; h=$(git hash-object -w $D/rebuild/build_candidates.ps1); m=$(git ls-files -s rebuild/build_candidates.ps1 | cut -d' ' -f1); git update-index --cacheinfo $m,$h,rebuild/build_candidates.ps1; t=$(git write-tree); rm -f $GIT_INDEX_FILE; unset GIT_INDEX_FILE
c=$(printf 'tools: compiler flags for the build of %s (local, never pushed)\n\nCo-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>\nClaude-Session: https://claude.ai/code/session_011aNt1Zsou47mBorH99JJjo\n' $N | git commit-tree $t -p $O); git diff --stat $O $c; rm -rf "${L:?}/v12/fc_$N"; echo "BASE=$c DROP=$O"
