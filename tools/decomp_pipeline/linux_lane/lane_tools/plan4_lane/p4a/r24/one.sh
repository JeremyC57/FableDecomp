#!/bin/bash
# one.sh ADDR SRC OLDSYM NEWSYM : compile HEAD row (cached) and SRC, compare old self with new
SRCABS=$(readlink -f $2)
source /tmp/claude-0/s/998039617953/scratchpad/p4a/vft2/env24.sh >/dev/null 2>&1
E=$S/p4a/r24; a=$1; src=$SRCABS; cd $S/wt_p4a24; old=$3; new=$4
h=$(ls rebuild/src/compiled/00/${a:2:2}/*_$a.cpp)
[ -f $E/obj/$a.head.obj ] || python3 $S/p4a/vft2/cc.py $a $h $E/obj/$a.head.obj > $E/obj/$a.head.log 2>&1
rm -f $E/obj/$a.new.obj; python3 $S/p4a/vft2/cc.py $a $src $E/obj/$a.new.obj > $E/obj/$a.new.log 2>&1; [ -f $E/obj/$a.new.obj ] || { echo "$a COMPILE_FAIL"; grep -i error $E/obj/$a.new.log | head -8 | cut -c1-300; exit 1; }
echo "$a $(python3 $S/p4a/vft2/cmpc.py $E/obj/$a.head.obj "$old" $E/obj/$a.new.obj "$new" | tr '\n' ' ')"
echo "  symdiff: $(diff <(python3 $S/p4a/vft2/cmpc.py $E/obj/$a.head.obj) <(python3 $S/p4a/vft2/cmpc.py $E/obj/$a.new.obj) | grep '^[<>]' | cut -c1-200 | tr '\n' ' ')"
echo "  undef: $(diff <(python3 $S/p4a/e3c/usyms.py $E/obj/$a.head.obj) <(python3 $S/p4a/e3c/usyms.py $E/obj/$a.new.obj) | grep '^[<>]' | cut -c1-200| tr '\n' ' ')"
