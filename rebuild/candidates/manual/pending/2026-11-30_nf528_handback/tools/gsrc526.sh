#!/usr/bin/env bash
# gsrc526.sh <tag> <batch>: witness501s grade_src of each batch row source against its retail address (leaf = // Leaf:), sequential.
: ${S:?}; W=$S/w22/agentNF528; t=$1; b=$2
for a in $(cat $W/batches/$b/rows.txt); do
  g=$(grep -m1 '^// Leaf:' $W/batches/$b/rows/$a.cpp | awk '{print $3}')
  bash $W/hptools/job_gsrc.sh $t $a $W/batches/$b/rows/$a.cpp "$g"
done
echo JOBDONE > $W/work/gsrc_$t.done
