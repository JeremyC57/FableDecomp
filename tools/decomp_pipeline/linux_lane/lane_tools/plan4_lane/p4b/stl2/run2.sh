#!/bin/bash
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S; cd $S/p4b/stl2
for a in "$@"; do N=$(grep -P "^$a\t" canon.tsv | cut -f2); r=$(T=40 bash p.sh $a "$N" 2>&1); pk=$(bash pkscreen.sh $a "$N" 2>&1 | head -3 | tr '\n' ' '); echo "$a $(echo "$r" | grep -o 'LEAFEQ [A-Z]*\|COMPILE FAIL' | head -1) new:$(echo "$r" | grep -o 'new self in port: [A-Za-z]*') $pk" | cut -c1-260; done
