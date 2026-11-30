#!/usr/bin/env bash
# job_h.sh: HEAD-source grade_src of the batch rows with their HEAD self (self_symbols.tsv), tags h1 (A1) / h3 (A3), for the spec. Sequential.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
cd /home/user/FableDecomp; A=$S/w22/agentNF530
for x in h1:A1 h3:A3; do t=${x%%:*}; b=${x#*:}; for a in $(cat $A/batches/$b/rows.txt); do
  ls $A/rv/work/$t/grade_${a}_*.json >/dev/null 2>&1 && continue
  s=$(awk -F'\t' -v a=$a '$1==a{print $2}' rebuild/oracles/self_symbols.tsv)
  bash $A/hptools/job_gsrc.sh $t $a $(ls rebuild/src/compiled/*/*/*_$a.cpp) "$s"; done; done
echo JOBDONE > $A/work/h.done
