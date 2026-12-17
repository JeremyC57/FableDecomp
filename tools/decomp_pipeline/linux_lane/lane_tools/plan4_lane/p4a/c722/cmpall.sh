#!/bin/bash
# cmpall.sh LIST : HEAD objects on the clean tree, then lane headers copied in, new objects, leaf compare, vtgate2, symbol diffs; headers restored
source /tmp/claude-0/s/998039617953/scratchpad/p4a/vft2/env22.sh
E=$S/p4a/c722; mkdir -p $E/obj
while read a old new; do h=$(ls rebuild/src/compiled/00/${a:2:2}/*_$a.cpp)
  [ -f $E/obj/$a.head.obj ] || python3 $S/p4a/vft2/cc.py $a $h $E/obj/$a.head.obj > $E/obj/$a.head.log 2>&1; done < $1
cp $E/new/hdr/CContainmentVolume.h $E/new/hdr/CTesselationData.h rebuild/include/engine/
while read a old new; do
  h=$(ls rebuild/src/compiled/00/${a:2:2}/*_$a.cpp); n=$E/new/$(basename $h)
  rm -f $E/obj/$a.new.obj; python3 $S/p4a/vft2/cc.py $a $n $E/obj/$a.new.obj > $E/obj/$a.new.log 2>&1 && [ -f $E/obj/$a.new.obj ] || { echo "$a COMPILE_FAIL"; grep -i "error" $E/obj/$a.new.log | head -5; continue; }
  echo "$a $(python3 $S/p4a/vft2/cmpc.py $E/obj/$a.head.obj "$old" $E/obj/$a.new.obj "$new" | tr '\n' ' ')"
  python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/vtgate2.py $E/obj/$a.new.obj | grep -v "^GATE2 OK" | sed "s/^/   vt: /"
done < $1
git checkout -- rebuild/include/engine/CContainmentVolume.h rebuild/include/engine/CTesselationData.h
while read a old new; do echo "$a symdiff: $(diff <(python3 $S/p4a/vft2/cmpc.py $E/obj/$a.head.obj) <(python3 $S/p4a/vft2/cmpc.py $E/obj/$a.new.obj) | grep '^[<>]' | tr '\n' ' ')"; done < $1
while read a old new; do echo "$a undefdiff: $(diff <(python3 $S/p4a/e3c/usyms.py $E/obj/$a.head.obj) <(python3 $S/p4a/e3c/usyms.py $E/obj/$a.new.obj) | grep '^[<>]' | tr '\n' ' ')"; done < $1
