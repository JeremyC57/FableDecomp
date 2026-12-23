#!/bin/bash
# vt2.sh HEADDIR NEWDIR ROW... : vtgate2 on both objects of a row with the landed tables, then vtbetter; prints the verdict and the lines that are not OK
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED2.env; cd $W; C=tools/decomp_pipeline/linux_lane/lane_tools/coordinator; h=$1; n=$2; shift 2; D=$L/vt2; mkdir -p $D; : > $D/gone.tsv
export VTG_EXTRA=${VTG_EXTRA:-/dev/null} VTG_HEAD_BINDINGS=$W/rebuild/oracles/reloc_bindings.tsv
for a in $*; do for x in h n; do python3 -B $C/vtgate2.py ${!x}/$a.obj > $D/${x}_$a.txt 2>&1; done
 v=$(tail -1 $D/n_$a.txt); if [ "$v" = "GATE2 OK" ]; then echo "$a OK (HEAD: $(tail -1 $D/h_$a.txt))"; continue; fi
 if python3 $C/vtbetter.py $a $D/h_$a.txt $D/n_$a.txt $D/gone.tsv $D > $D/b_$a.txt 2>&1; then echo "$a better"; else echo "$a REFUSED"; fi; grep -E "BAD|SHORT|LONGER|RTTI" $D/n_$a.txt | grep -v "^GATE2\|BAD notes" | cut -c1-230; done
