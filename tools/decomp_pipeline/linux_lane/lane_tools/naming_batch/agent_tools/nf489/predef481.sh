#!/usr/bin/env bash
# predef481.sh <batch>: for each renames target that is a landed row: clang precheck of its HEAD source; when it passes and the lock is free,
# (coordinator 2026-11-28: HEAD compiles of definers take NO locks) list it as a definer. Writes work/<b>_defs.txt (definers to compile) and work/<b>_defgot.txt (locks claimed here, released by gates481.sh).
: ${S:?}; W=$S/w22/agentNF489; b=$1; cd $W; LOCK=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/lock.sh
cut -f4 batches/$b/renames.tsv | sort -u > work/${b}_tg.txt; : > work/${b}_defs.txt; : > work/${b}_defgot.txt
for t in $(cat work/${b}_tg.txt); do
  s=$(python3 tools/src.py $t 2>/dev/null | awk '{print $2}'); [ -f "$s" ] || continue
  if [ -f work/g/${t}_D/$t.obj ]; then echo $t >> work/${b}_defs.txt; continue; fi
  o=$(cat $S/w22/nflocks/$t/owner 2>/dev/null || echo released)
  if [ "$o" != released ] && [ "$o" != NF489 ]; then echo "DEFINER_LOCKED $t $o"; continue; fi
  bash tools/pre481.sh work/pre_def_$b.log $s
  if tail -2 work/pre_def_$b.log | grep -q "^PASS"; then echo $t >> work/${b}_defs.txt; else echo "DEFINER_PREFAIL $t"; fi
done
echo "defs $(wc -l < work/${b}_defs.txt) claimed $(wc -l < work/${b}_defgot.txt)"
