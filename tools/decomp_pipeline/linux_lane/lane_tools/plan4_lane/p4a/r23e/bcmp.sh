#!/bin/bash
# bcmp.sh BINDER : compile HEAD and new binder; leaf (catalog self) bytes, reloc renames, undefined symbol diff
source /tmp/claude-0/s/998039617953/scratchpad/p4a/vft2/env23.sh >/dev/null 2>&1
E=$S/p4a/r23e; b=$1; cd $S/wt_p4a23
h=$(ls rebuild/src/compiled/00/${b:2:2}/*_$b.cpp); n=$E/new/$(basename $h)
self=$(awk -F'\t' -v a=$b '$1==a{print $2}' rebuild/oracles/self_symbols.tsv | head -1)
[ -f $E/obj/$b.head.obj ] || python3 $S/p4a/vft2/cc.py $b $h $E/obj/$b.head.obj > $E/obj/$b.head.log 2>&1
rm -f $E/obj/$b.new.obj; python3 $S/p4a/vft2/cc.py $b $n $E/obj/$b.new.obj > $E/obj/$b.new.log 2>&1; [ -f $E/obj/$b.new.obj ] || { echo "$b COMPILE_FAIL"; grep -i error $E/obj/$b.new.log | head -5 | cut -c1-250; exit 1; }
echo "$b [$self] $(python3 $S/p4a/vft2/cmpc.py $E/obj/$b.head.obj "$self" $E/obj/$b.new.obj "$self" | tr '\n' ' ')"
echo "  undef: $(diff <(python3 $S/p4a/e3c/usyms.py $E/obj/$b.head.obj) <(python3 $S/p4a/e3c/usyms.py $E/obj/$b.new.obj) | grep '^[<>]' | cut -c1-200 | tr '\n' ' ')"
echo "  defs: $(diff <(python3 $S/p4a/vft2/cmpc.py $E/obj/$b.head.obj) <(python3 $S/p4a/vft2/cmpc.py $E/obj/$b.new.obj) | grep '^[<>]' | cut -c1-120 | tr '\n' ' ')"
