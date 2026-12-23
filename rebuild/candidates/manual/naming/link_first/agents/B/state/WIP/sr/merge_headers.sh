#!/bin/bash
# merge_headers.sh : base include tree + the 12 lanes' headers.patch, three-way per file -> $S/sr/merge/include ; conflicts listed in merge/CONFLICTS.txt
S=/opt/fable_lane; M=$S/sr/merge; B=$S/wt_coord/rebuild/include; rm -rf $M; mkdir -p $M/lane; cp -r $B $M/include; : > $M/CONFLICTS.txt
for i in 1 2 3 4 5 6 7 8 9 10 11 12; do
  L=$M/lane/$i; mkdir -p $L/rebuild; cp -r $B $L/rebuild/include; P=$S/sr/SR$i/recipes/headers.patch; ok=
  for d in "$L" "$L/rebuild/include"; do for p in 0 1 6; do (cd $d; patch -p$p --dry-run -s -f < $P >/dev/null 2>&1) && { (cd $d; patch -p$p -s -f --no-backup-if-mismatch < $P); ok=1; break 2; }; done; done
  [ $ok ] || { echo "SR$i DOES NOT APPLY" | tee -a $M/CONFLICTS.txt; continue; }
  # one opt-in per device: SR10 / SR7 wrote the same code under other names (compared by main)
  sed -i 's/FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_HANDLE_SIZE_BODY/FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY/g; s/FABLE_RETAIL_CDEFPOINTER_CEXPRESSIONDEF_RELEASE_SIZE_BODY/FABLE_RETAIL_CDEFPOINTER_CEXPRESSIONDEF_SIZE_BODY/g; s/FABLE_RETAIL_CANIMFILTERNOGROUP_SIZE_DTOR/FABLE_RETAIL_CANIMFILTERNOGROUP_DTOR_SIZE_BODY/g' $L/rebuild/include/engine/CDefPointer.h $L/rebuild/include/engine/CAnimFilterNoGroup.h
  n=0; while read -r f; do n=$((n+1)); mkdir -p $(dirname $M/include/$f)
    if [ ! -f $B/$f ]; then if [ ! -f $M/include/$f ]; then cp $L/rebuild/include/$f $M/include/$f; elif ! cmp -s $M/include/$f $L/rebuild/include/$f; then echo "SR$i $f NEW IN TWO LANES, different" >> $M/CONFLICTS.txt; fi
    elif [ $f = engine/CDefPointer.h ]; then cp $L/rebuild/include/$f $M/cdp_$i.h   # blocks inserted at the same place: union_blocks.py below
    elif [ $f = engine/CAnimFilterNoGroup.h ] && ! cmp -s $M/include/$f $B/$f; then :   # second copy of the same opt-in
    else git merge-file -L merged -L base -L SR$i $M/include/$f $B/$f $L/rebuild/include/$f 2>/dev/null; r=$?; [ $r = 0 ] || echo "SR$i $f $r conflict(s)" >> $M/CONFLICTS.txt; fi
  done < <(cd $L/rebuild/include; diff -rq . $B | sed -nE 's#^Files \./(.*) and .* differ$#\1#p; s#^Only in \./?([^:]*): (.*)$#\1/\2#p' | sed 's#^/##')
  echo "SR$i files $n"; rm -rf $L
done
python3 $S/sr/union_blocks.py $B/engine/CDefPointer.h $M/include/engine/CDefPointer.h $M/cdp_*.h >> $M/CONFLICTS.txt; rm -f $M/cdp_*.h
cp -r $S/sr/merge_fix/include/. $M/include/   # hand-resolved headers
echo "== conflicts"; cat $M/CONFLICTS.txt; echo "changed or new: $(diff -rq $M/include $B | wc -l)"
