#!/bin/bash
# gentry.sh LIST : gen_hdrhome + try for each (addr owner sym); results in probe/gentry.log
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; D=$S/p9_pb1; cd $D/probe
CC=$S/wt_p3/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py
while IFS=$'\t' read a o s; do
  r=$(python3 $D/tools/gen_hdrhome.py $a $o "$s" g_$a.cpp 2>&1 | head -1)
  case "$r" in OK*) ;; *) echo "$a GEN $r" >> gentry.log; continue;; esac
  g=$(nice -n 15 bash $D/tools/try.sh g_$a.cpp $a | head -1)
  c=$( [ -f $D/try/g_$a/$a.obj ] && python3 $CC "$s" $D/try/g_$a/$a.obj $D/try/s_$o/$o.obj 2>&1 | tail -1)
  echo "$a $o | $g | $c" >> gentry.log
done < $1
echo GENTRY_DONE >> gentry.log
