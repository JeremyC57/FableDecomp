#!/bin/bash
# finish.sh KITNAME : copy the scrubbed gate log + base commit into the kit's logs/
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p9_cx1/env.sh; K=$FABLE_KITS_OUT/$1; mkdir -p $K/logs
sed "s#$S#\$S#g" $FABLE_P5_WORK/gate/$1.log > $K/logs/land_check.log; git -C $S/wt_cx1 log -1 --format=%h > $K/logs/GATED_AT.txt
[ -s $FABLE_P5_WORK/gate/$1/NOHOME_gained.txt ] && sed "s#$S#\$S#g" $FABLE_P5_WORK/gate/$1/NOHOME_gained.txt > $K/logs/NOHOME_gained.txt
grep -rl "/tmp/claude" $K/README.md $K/stage $K/logs 2>/dev/null; find $K -size +400k; tail -1 $K/logs/land_check.log
