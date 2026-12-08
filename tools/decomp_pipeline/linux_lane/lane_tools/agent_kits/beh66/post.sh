#!/bin/bash
# post.sh <batchdir> <tag>: after grade.sh -- SELF.tsv, pk_all per row object (PK.tsv), the vftable gate (VTGATE.txt), ppcheck R1 (0 ctor decls).
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
B=$1; tag=$2; L=$A/lvw_$tag
{ echo -e "address\tsymbol\tstatus\tleaf_given"; while IFS=$'\t' read a c n leaf rest; do g=$(grep -E "^$a\s" $B/vland.log | awk '{print $2}' | head -1); echo -e "$a\t$leaf\t$g\t$leaf"; done < $B/spec.tsv; } > $B/SELF.tsv
bash $A/tools/pkrun.sh $L $B/SELF.tsv $B/PK.tsv
: > $B/VTGATE.txt
while IFS=$'\t' read a c n leaf c5 vt; do o=$(find $L -path "*/$a/$a.obj" | head -1); echo "== $a $c vftable 0x$vt" >> $B/VTGATE.txt; python3 $A/tools/vtgate.py $o "$c" $vt >> $B/VTGATE.txt 2>&1; python3 $A/tools/vtgate2.py $o >> $B/VTGATE.txt 2>&1; done < $B/spec.tsv
for f in $B/src/????????.cpp; do a=$(basename $f .cpp); c=$(awk -F'\t' -v a=$a '$1==a{print $2}' $B/spec.tsv); c0=${c##*::}
  pp=$(clang++ -E -P -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -isystem $S/wine/vc71rtm/include -I ${HOVL:-$A/HEADERS} -I $W/rebuild/include $f 2>/dev/null)
  n=$(echo "$pp" | grep -cE "(^|[^~:A-Za-z0-9_])${c0}\s*\(\s*\)\s*;"); m=$(echo "$pp" | grep -cE "\bAlloc\s*\(\s*\)\s*;")
  echo "$a $c ctor_decls=$n alloc_decls=$m"; done > $B/PPCHECK.txt
echo "PK: $(awk -F'\t' '{print $3}' $B/PK.tsv | sort | uniq -c | tr '\n' ' ')"; echo "VTGATE: $(grep -c "GATE OK" $B/VTGATE.txt) OK, $(grep -c "GATE BAD" $B/VTGATE.txt) BAD; GATE2 $(grep -c "GATE2 OK" $B/VTGATE.txt) OK, $(grep -c "GATE2 BAD" $B/VTGATE.txt) BAD"
echo "PPCHECK: $(grep -c 'ctor_decls=0 alloc_decls=1' $B/PPCHECK.txt) of $(wc -l < $B/PPCHECK.txt) R1-form"
