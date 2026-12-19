#!/bin/bash
# var.sh SRC "DEF1 DEF2" : prepend #defines (space sep, "-NAME" removes a define) and report q2 diff count
src=$1; shift
for set in "$@"; do
  t=$FABLE_P5_WORK/var_tmp.cpp
  python3 - "$src" "$set" "$t" <<'P'
import sys
s=open(sys.argv[1]).read(); out=sys.argv[3]
adds=[];
for d in sys.argv[2].split():
    if d.startswith('-'): s=s.replace('#define FABLE_RETAIL_%s\n'%d[1:],'')
    else: adds.append('#define FABLE_RETAIL_%s\n'%d)
i=s.index('#define'); s=s[:i]+''.join(adds)+s[i:]
open(out,'w').write(s)
P
  python3 tools/q2.py 007a56b0 $t '?FrameUpdate@CTCForcePushPower@@UAEXXZ' --len 1998 > var_out.txt 2>&1
  echo "[$set] $(head -1 var_out.txt | cut -d' ' -f2) $(grep -c '^[-+]' var_out.txt)"
done
