#!/bin/bash
# c_watch.sh: a line for each new commit of account C on origin/FullDecomp-C (its log entries, kits and claims); polls every 60 s
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/wt_gate2; f=$S/c_watch.last; [ -s $f ] || git ls-remote origin refs/heads/FullDecomp-C | cut -f1 > $f
while true; do
  n=$(git ls-remote origin refs/heads/FullDecomp-C 2>/dev/null | cut -f1); o=$(cat $f)
  if [ -n "$n" ] && [ "$n" != "$o" ]; then git fetch -q origin FullDecomp FullDecomp-C 2>/dev/null
    git log --no-merges --format='C %h %s' $o..$n --not origin/FullDecomp 2>/dev/null | head -8
    git diff $o $n -- docs/journal/2026-11/COORDINATION_LOG.md 2>/dev/null | grep -E '^\+(## .* C|C->)' | cut -c2-600 | head -12; echo $n > $f; fi
  sleep 60; done
