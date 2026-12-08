#!/bin/bash
# cmpall.sh <run> <addr:leaf:len>...: cmp.sh each row of a run with the run's HEADERS as overlay -> <run>/logs/cmp_<addr>.txt
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66
R=$1; shift; mkdir -p $R/logs $R/HEADERS
for x in "$@"; do a=${x%%:*}; r=${x#*:}; l=${r%:*}; n=${r##*:}
  HOVL=$R/HEADERS NDIFF=40 bash $A/tools/cmp.sh $R/rows/$a.cpp "$l" ${a#00} $n > $R/logs/cmp_$a.txt 2>&1; echo "$a $(head -c 300 $R/logs/cmp_$a.txt | head -2 | tr '\n' ' ')"; done
