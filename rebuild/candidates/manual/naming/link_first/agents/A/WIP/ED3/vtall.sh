#!/bin/bash
# vtall.sh ROWS OUT.tsv [OBJDIR SUFFIX] : vtgate2 at HEAD's name tables on RS2's finished objects of the rows (or other objects), judged as gate step 6 does (OK / HEAD's lines / vtbetter): row, verdict, wrong slot lines
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED3.env; cd $W; C=tools/decomp_pipeline/linux_lane/lane_tools/coordinator; O=${3:-$S/research/RS2/work/cl}; X=${4:-ver.obj}; D=$L/vtall; mkdir -p $D
flt() { grep -v '^VTG_EXTRA' "$1" | grep -vE '^\s*[0-9]+ OK ' | sed -E 's/^[0-9a-f]*(\.[a-z]+)?\.obj //; s/A0x[0-9a-f]{8}/A0x/g'; }
for a in $(cat $1); do grep -q "^$a" $2 2>/dev/null && continue; o=$O/$a.$X; [ -f $o ] || { printf '%s\tNOOBJ\t\n' $a >> $2; continue; }
  timeout 200 python3 -B $C/vtgate2.py $o > $D/n_$a.txt 2>&1; sed -i "s/^$a\.[a-z]*\.obj/$a.obj/" $D/n_$a.txt; if [ "$(tail -1 $D/n_$a.txt)" = "GATE2 OK" ]; then v=OK; else
    timeout 200 python3 -B $C/vtgate2.py $S/lanes/LK2/lp4/obj/$a.obj > $D/h_$a.txt 2>&1; if diff <(flt $D/n_$a.txt) <(flt $D/h_$a.txt) >/dev/null; then v=HEAD; elif python3 $C/vtbetter.py $a $D/h_$a.txt $D/n_$a.txt /dev/null $D > $D/b_$a.txt 2>&1; then v=BETTER; else v=STOP; fi; fi
  printf '%s\t%s\t%s\n' $a $v "$(grep -E '^\s*[0-9]+ BAD|not found|LONGER|short' $D/n_$a.txt | cut -c1-230 | tr '\n\t' '| ' )" >> $2; done; echo END
