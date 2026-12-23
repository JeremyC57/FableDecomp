#!/bin/bash
# debtobj.sh KDIR : (env2) compiles the HEAD text of each PK_DEBT emitter that the builder left no object of, for the step 5 pre-check (the gate compiles its own)
K=$1; { tail -n +2 $K/out/PK_DEBT.tsv; tail -n +2 $K/pkd.tsv; } 2>/dev/null | cut -f3 | sort -u | while read e; do [ -n "$e" ] || continue; o=$K/out/_work/obj; [ -f $o/$e.head.obj ] || [ -f $o/$e.hcopy.obj ] && continue
 (cd $W; p=$(ls rebuild/src/compiled/*/*/*_$e.cpp); mkdir -p $K/debt/$e; git show HEAD:$p > $K/debt/$e.cpp; nice -n 10 python3 -I -B $LT/pk_all/one.py $p $e $K/debt/$e $(tr -d '\r' < $p | sed -n 's#^//[[:space:]]*Flags:[[:space:]]*##p' | head -1) > $K/debt/$e.out 2>&1; cp $K/debt/$e/$e.obj $o/$e.head.obj; echo "debt emitter $e compiled"); done
