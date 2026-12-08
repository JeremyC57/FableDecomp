#!/bin/bash
# sweep.sh <src> <tagprefix> <flag...>: one trace per flag value (diagnostic only, not a grade)
W=/opt/fable_lane/w22/b1208/00ddd430; src=$1; p=$2; shift 2
for f in "$@"; do
  bash $W/binl/tr.sh $src ${p}_${f#/} $f
  echo "$f $(sed -n '2,$p' $W/binl/${p}_${f#/}.txt | awk '{printf "%s", ($3=="r=1"?"1":"0")}') ctimer:$(grep 'CTimer@@QAE@XZ' $W/binl/${p}_${f#/}.txt | grep '??1' | awk '{printf "%s", ($3=="r=1"?"1":"0")}') n=$(head -1 $W/binl/${p}_${f#/}.txt | awk '{print $2}')" >> $W/binl/${p}_sweep.txt
done
