#!/bin/bash
# runshard.sh <owner> <start|end> <worktree at the census commit> : claim shards from SHARDS.tsv until none is todo; 2 workers per shard.
# Writes per-row pairs into $S/census/cache (address + sha1 of the source); each row's object is deleted once read.
OWN=$1; FROM=$2; WT=$3
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; C=$S/census
source $S/wine/env.sh
export FABLE_ROOT=$WT FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003
cd $WT
while true; do
  read id lst < <(python3 $C/shard.py claim $OWN $FROM)
  [ -z "$id" ] && break
  echo "$(date +%T) $OWN shard $id start" >> $C/logs/shards.log
  for w in 0 1; do CENSUS_TAG=$OWN-$id- python3 $C/drv.py $w 2 $lst > $C/logs/$OWN-$id-$w.out 2>&1 & done; wait
  rm -rf $C/work/w$OWN-$id-*
  python3 $C/shard.py done $id $WT >> $C/logs/shards.log
  echo "$(date +%T) $OWN shard $id end" >> $C/logs/shards.log
done
echo "$(date +%T) $OWN no todo shard left" >> $C/logs/shards.log
