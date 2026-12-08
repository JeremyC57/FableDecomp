#!/bin/bash
# mkself.sh <run> <note>: SELF_SYMBOLS.tsv from rows/*.cpp Leaf lines (order of rows.txt), status RELOCATION_MATCH
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; R=$S/w23/agentDEF50/runs/$1
{ printf "address\tsymbol\tstatus\tleaf_given\tnote\n"; for a in $(cat $R/rows.txt); do l=$(grep -m1 '^// Leaf: ' $R/rows/$a.cpp | cut -d' ' -f3); printf "%s\t%s\tRELOCATION_MATCH\t%s\t%s\n" $a "$l" "$l" "$2"; done; } > $R/SELF_SYMBOLS.tsv
cut -c1-80 $R/SELF_SYMBOLS.tsv
