#!/usr/bin/env bash
# gates2.sh <batch>: wfb1 extra per-row gates on runpair481's objects (no compile): maskcmp (relocation-masked leaf compare with the new
# relocations stated), pk_all with --addrs for the gained pick-any copies (WFB1P3: the six retail addresses below; vftable slot 0 values
# read from Fable.exe, ?Close@CSalEvent from its table line), laymove r3 when evidence/layout/spec.tsv exists.
set -u
: ${S:?}; W=$S/w22/wfb1/P3; b=$1; B=$W/batches/$b; E=$B/evidence; R=/home/user/FableDecomp; LT=$R/tools/decomp_pipeline/linux_lane/lane_tools
[ -e $S/LANDING_IN_PROGRESS ] && { echo "LANDING_IN_PROGRESS: refused"; exit 3; }
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
mkdir -p $E/maskcmp $E/pk_addrs $E/layout; : > $E/maskcmp/SUMMARY.txt; : > $E/pk_addrs/SUMMARY.txt
printf '%s\t%s\n' '??_G?$CDynamicObjectHeap@$0BI@$0DFF@@@UAEPAXI@Z' 00af8a40 '??_G?$CDynamicObjectHeap@$0DI@$0BA@@@UAEPAXI@Z' 00b49710 '??_GCSalEvent@@UAEPAXI@Z' 00c5e440 '?Close@CSalEvent@@QAEXXZ' 00c5e130 '??_GCANavQuadTreeNode@@UAEPAXI@Z' 00a19c00 '??_GCNavBlockedQuadTreeNode@@UAEPAXI@Z' 00a7d990 > $E/pk_addrs/addrs.tsv
for a in $(cat $B/rows.txt); do
  H=$(find $W/work/wd_${b}h -name "$a.obj"|head -1); N=$(find $W/work/wd_${b}n -name "$a.obj"|head -1)
  HL=$(awk -F'\t' -v a=$a '$1==a{print $2}' $W/work/HEADLEAF.tsv); L=$(grep -m1 -o '^// Leaf: .*' $B/rows/$a.cpp | sed 's|// Leaf: ||; s/[[:space:]]*$//')
  python3 $W/tools/maskcmp.py $H $N "$HL" "$L" > $E/maskcmp/$a.txt
  echo "$a $(grep NEW_RELOC $E/maskcmp/$a.txt) | $(tail -1 $E/maskcmp/$a.txt)" >> $E/maskcmp/SUMMARY.txt
  timeout 900 python3 $LT/pk_all/pk_all.py "$N" $a "--leaf=$L" --tsv --merge-anon --fold-eg --addrs=$E/pk_addrs/addrs.tsv > $E/pk_addrs/pk_n_$a.txt 2>&1
  echo "$a neq=$(grep -c NEQ $E/pk_addrs/pk_n_$a.txt) | $(grep -v '^#' $E/pk_addrs/pk_n_$a.txt | cut -f1-10 | tr '\n' ';')" >> $E/pk_addrs/SUMMARY.txt
done
cd $R; [ -f $E/layout/spec.tsv ] && python3 $LT/layout/laymove.py $E/layout/spec.tsv $E/layout/laymove.tsv $W/work/laydump > $E/layout/laymove.log 2>&1
echo GATES2_DONE
