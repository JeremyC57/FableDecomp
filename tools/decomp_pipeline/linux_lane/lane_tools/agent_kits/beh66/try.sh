#!/bin/bash
# try.sh <pre.h> <body.cpp> <leaf> <addr> <len>: concatenate preamble + body, compile and compare.
cat $1 $2 > ${2%.cpp}_full.cpp
NDIFF=${NDIFF:-12} /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/cmp.sh ${2%.cpp}_full.cpp "$3" $4 $5
