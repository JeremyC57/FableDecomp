#!/bin/bash
# post2.sh <run> <hints...>: after gsub.sh grades: SELF_SYMBOLS.tsv from rows' // Leaf:, objects of every $A/lvw_<run>_* merged, pk_all (PK_post.tsv),
# vtgate2 (logs/vtgate2.txt) and xcheck relocation symbols with sym=addr hints (logs/relocs.txt); prints a summary
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
R=$1; shift; n=$(basename $R); L=$A/work/$n/lvall; rm -rf $L; mkdir -p $L; for d in $A/lvw_${n}_*; do cp -r $d/* $L/ 2>/dev/null; done
cd $W; { echo -e "address\tsymbol\tstatus\tleaf_given"; for a in $(cat $R/rows.txt); do l=$(grep -m1 '^// Leaf:' $R/rows/$a.cpp | cut -d' ' -f3); echo -e "$a\t$l\tRELOCATION_MATCH\t$l"; done; } > $R/SELF_SYMBOLS.tsv
bash $A/tools/pkrun.sh $L $R/SELF_SYMBOLS.tsv $R/PK_post.tsv
: > $R/logs/vtgate2.txt; : > $R/logs/relocs.txt
for a in $(cat $R/rows.txt); do o=$(find $L -name "$a.obj"|head -1); l=$(grep -m1 '^// Leaf:' $R/rows/$a.cpp | cut -d' ' -f3)
  echo "== $a" >> $R/logs/vtgate2.txt; python3 $S/w23/tools/vtgate2.py $o >> $R/logs/vtgate2.txt 2>&1
  echo "== $a" >> $R/logs/relocs.txt; python3 $A/tools/xcheck.py $o "$l" "$@" >> $R/logs/relocs.txt 2>&1; done
: > $R/logs/vtgate2_extra.txt; for a in $(cat $R/rows.txt); do o=$(find $L -name "$a.obj"|head -1); echo "== $a" >> $R/logs/vtgate2_extra.txt; VTG_EXTRA=$R/SELF_SYMBOLS.tsv python3 $S/w23/tools/vtgate2.py $o 2>&1 | grep -v '^VTG_EXTRA' >> $R/logs/vtgate2_extra.txt; done   # BEH55: the run's own slot selves
cut -f1-4 $R/PK_post.tsv; echo "GATE2 (VTG_EXTRA) OK: $(grep -c 'GATE2 OK' $R/logs/vtgate2_extra.txt)/$(wc -l < $R/rows.txt)"; echo "GATE2 OK: $(grep -c 'GATE2 OK' $R/logs/vtgate2.txt)/$(wc -l < $R/rows.txt)"; grep -E '^XCHECK|^  \?\?' $R/logs/relocs.txt | cut -c1-170; rm -rf $L
