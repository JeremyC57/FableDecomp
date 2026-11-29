#!/usr/bin/env bash
# pipe488.sh <batch>: the NF488 gate chain, one heavy step at a time (background): run484.sh (vland HEAD v new, objgate, pk, xrcheck, strict)
# -> link488.sh (/FORCE link with self flips watched + planted control) -> censuscand483 + census483.sh (self census compiles, no locks)
# -> selfcensus486.py -> namegate484.py (gate of record). Each grade / link step has its own timeout 900 inside the called scripts.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w22/agentNF490; b=$1
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1; cd $W
bash tools/run484.sh $b > work/run_$b.out 2>&1
bash tools/link488.sh $b > work/link_$b.nohup 2>&1
python3 tools/censuscand483.py work/cand_$b.tsv $(cat batches/$b/rows.txt) > work/cand_$b.out 2>&1
cut -f3 work/cand_$b.tsv | tr ',' '\n' | grep . | sort -u > work/census_${b}_addrs.txt
bash tools/census483.sh $b work/census_${b}_addrs.txt
python3 tools/selfcensus486.py $b work/cand_$b.tsv > work/selfcensus_$b.out 2>&1
timeout 900 python3 tools/namegate484.py $b > work/ng484_$b.out 2>&1
echo done > work/pipe_$b.done
