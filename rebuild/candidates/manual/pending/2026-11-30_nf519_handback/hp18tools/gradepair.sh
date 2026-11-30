#!/usr/bin/env bash
# gradepair.sh <paydir> <gdir> <addr...>: grade.sh HEAD (root_head, <paydir>/head) then new (root_new, <paydir>/new), strict on.
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF519
P=$1; G=$2; shift 2
ROOTDIR=$W/work/root_head bash $W/tools/grade.sh $P/head $G/head "$@"
ROOTDIR=$W/work/root_new bash $W/tools/grade.sh $P/new $G/new "$@"
echo PAIRDONE > $G/pair.done
