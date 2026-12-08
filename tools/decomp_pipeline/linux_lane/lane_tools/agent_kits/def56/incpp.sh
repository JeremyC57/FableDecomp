#!/bin/bash
# incpp.sh <list> <overlay> <out>: every listed includer preprocessed (clang -E -P) with and without the overlay; same / DIFF / ERR
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; W=$S/w23/wt_DEF56; cd $W
CL="clang++ -E -P -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -D_USE_ANSI_CPP -isystem $S/wine/vc71rtm/include"
for f in $(cat $1); do a=$($CL -I $W/rebuild/include $f 2>/dev/null); ra=$?; b=$($CL -I $2 -I $W/rebuild/include $f 2>/dev/null); rb=$?
  if [ $ra -ne 0 ] || [ $rb -ne 0 ]; then echo "ERR($ra/$rb) $f"; elif [ "$a" == "$b" ]; then echo "same $f"; else echo "DIFF $f"; fi; done > $3
cut -d" " -f1 $3 | sort | uniq -c
