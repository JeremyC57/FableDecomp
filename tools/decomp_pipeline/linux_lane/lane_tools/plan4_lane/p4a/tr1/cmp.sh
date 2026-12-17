#!/bin/bash
# cmp.sh : compile HEAD and new of every binder in new/, leafeq (the graded COMDAT) under its map lines from edits.tsv; extra object symbol diff
source /tmp/claude-0/s/998039617953/scratchpad/p4a/vft2/env15.sh
E=$S/p4a/tr1; mkdir -p $E/obj; KT=tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit
for n in $E/new/*.cpp; do b=$(basename $n .cpp); a=${b##*_}; h=$(ls rebuild/src/compiled/00/${a:2:2}/$b.cpp)
  [ -f $E/obj/$a.head.obj ] || python3 $S/p4a/vft2/cc.py $a $h $E/obj/$a.head.obj > /dev/null
  rm -f $E/obj/$a.new.obj; python3 $S/p4a/vft2/cc.py $a $n $E/obj/$a.new.obj > $E/obj/$a.new.log 2>&1; [ -f $E/obj/$a.new.obj ] || { echo "$a COMPILE_FAIL $(grep -m2 error $E/obj/$a.new.log)"; continue; }
  { printf 'old\tnew\n'; awk -F'\t' -v a=$a '$1==a{print $3"\t"$4}' $E/edits.tsv | sort -u; } > $E/obj/$a.map
  leaf=$(awk -F"\t" -v a=$a '$1==a{print $2}' $E/leaves.tsv)
  r=$(python3 $KT/leafeq.py $E/obj/$a.head.obj $E/obj/$a.new.obj "$leaf" "$leaf" $E/obj/$a.map 2>&1 | tail -1)
  d=$(diff <(python3 $S/p4a/vft2/cmpc.py $E/obj/$a.head.obj) <(python3 $S/p4a/vft2/cmpc.py $E/obj/$a.new.obj) | grep -c '^[<>]')
  u=$(diff <(python3 $S/p4a/e3c/usyms.py $E/obj/$a.head.obj | sort) <(python3 $S/p4a/e3c/usyms.py $E/obj/$a.new.obj | sort) | grep '^[<>]' | wc -l)
  echo "$a $r defdiff=$d undefdiff=$u maplines=$(($(wc -l < $E/obj/$a.map)-1))"
done
