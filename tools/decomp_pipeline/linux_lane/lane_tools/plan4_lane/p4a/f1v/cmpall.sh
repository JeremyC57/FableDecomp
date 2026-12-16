#!/bin/bash
# cmpall.sh LIST : LIST lines "addr old_leaf new_leaf"; compiles HEAD and lane-new sources, compares leaf COMDATs, runs vtgate2 on new
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/p4a/vft2/env11.sh
E=$S/p4a/f1v; mkdir -p $E/obj
while read a old new; do
  h=$(ls /home/user/FableDecomp/rebuild/src/compiled/00/${a:2:2}/*_$a.cpp); n=$E/new/$(basename $h)
  [ -f $E/obj/$a.head.obj ] || python3 $S/p4a/vft2/cc.py $a $h $E/obj/$a.head.obj >/dev/null
  rm -f $E/obj/$a.new.obj; python3 $S/p4a/vft2/cc.py $a $n $E/obj/$a.new.obj > $E/obj/$a.new.log 2>&1 && [ -f $E/obj/$a.new.obj ] || { echo "$a COMPILE_FAIL"; tail -5 $E/obj/$a.new.log; continue; }
  echo "$a $(python3 $S/p4a/vft2/cmpc.py $E/obj/$a.head.obj "$old" $E/obj/$a.new.obj "$new" | tr '\n' ' ')"
  python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/vtgate2.py $E/obj/$a.new.obj | grep -v "^GATE2 OK" | sed "s/^/   vt: /"
done < $1
# symbol diff (defined) new vs head
while read a old new; do echo "$a symdiff: $(diff <(python3 $S/p4a/vft2/cmpc.py $E/obj/$a.head.obj) <(python3 $S/p4a/vft2/cmpc.py $E/obj/$a.new.obj) | grep '^[<>]' | tr '\n' ' ')"; done < $1
while read a old new; do echo "$a undefdiff: $(diff <(python3 $S/p4a/e3c/usyms.py $E/obj/$a.head.obj) <(python3 $S/p4a/e3c/usyms.py $E/obj/$a.new.obj) | grep '^[<>]' | tr '\n' ' ')"; done < $1
