#!/bin/bash
# pkq.sh ADDR LEAF : pk_all on the q2 object, NEQ/EQ lines only
source /tmp/claude-0/s/998039617953/scratchpad/p8_mc2.env
cd $W; python3 -I -B $LT/pk_all/pk_all.py $FABLE_P5_WORK/q/$1/$1.obj $1 "--leaf=$2" --tsv --nohome=rebuild/oracles/nohome_copies.tsv --reach-vtables 2>&1 | grep -P "^(NEQ|EQ|NOADDR|NOHOME)" | awk -F'\t' '{print $1, $3, $6, $7, $9, $NF}' | grep -v "^NOADDR .* n " 
