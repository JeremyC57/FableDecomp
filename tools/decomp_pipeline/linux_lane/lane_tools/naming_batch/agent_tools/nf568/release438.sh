#!/usr/bin/env bash
# release423.sh <batch...>: keep NF438 locks only on the ACCEPT rows of the given batches; release every other NF438 lock
W=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentNF568; L=$(dirname $W)/nflocks
cat $(for b in "$@"; do echo $W/batches/$b/rows.txt; done) | sort -u > $W/work/accept_rows.txt
n=0; for d in $L/*/; do a=$(basename $d); if [ "$(cat $d/owner 2>/dev/null)" = NF443 ] && ! grep -qx $a $W/work/accept_rows.txt; then echo released > $d/owner; n=$((n+1)); fi; done; echo released $n
