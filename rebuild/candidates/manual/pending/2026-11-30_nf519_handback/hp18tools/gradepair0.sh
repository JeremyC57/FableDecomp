#!/usr/bin/env bash
# gradepair0.sh <paydir> <gdir> <addr...>: as gradepair.sh with strict headers off (the land grade of strict-debt rows).
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF519
P=$1; G=$2; shift 2
STRICT=0 ROOTDIR=$W/work/root_head bash $W/tools/grade.sh $P/head $G/head "$@"
STRICT=0 ROOTDIR=$W/work/root_new bash $W/tools/grade.sh $P/new $G/new "$@"
echo PAIRDONE > $G/pair.done
