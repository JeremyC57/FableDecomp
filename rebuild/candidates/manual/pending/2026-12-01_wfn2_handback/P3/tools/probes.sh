#!/usr/bin/env bash
# probes.sh <tag> <addr> [<tag> <addr> ...]: run probe569.sh for each pair (draft drafts/<addr>.cpp, or drafts/<tag>.cpp when present), sequentially.
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; P=$S/w22/wfn2/P3
while [ $# -ge 2 ]; do t=$1; a=$2; shift 2
  d=$P/drafts/$a.cpp; [ -f $P/drafts/$t.cpp ] && d=$P/drafts/$t.cpp
  bash $P/tools/probe569.sh $t $a $d
done
