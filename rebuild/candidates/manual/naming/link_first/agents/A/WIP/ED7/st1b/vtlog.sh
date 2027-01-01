#!/bin/bash
# vtlog.sh KIT OUT : vtgate2 on the head object and the kit object of the twelve script rows, then vtbetter where the kit object is not GATE2 OK
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh
C=tools/decomp_pipeline/linux_lane/lane_tools/coordinator; O=$KITS/$1/_work/obj; X=$L/vtlog; mkdir -p $X; : > $X/gone.tsv; : > $2; export VTG_EXTRA=/dev/null VTG_HEAD_BINDINGS=$W/rebuild/oracles/reloc_bindings.tsv
for a in 00cfa660 00cfac20 00cfac40 00d6ef20 00d782c0 00d782e0 00e81f60 00e8b730 00e8b750 00ed4aa0 00ed7620 00ed7640; do
 for x in head new; do cp $O/$a.$x.obj $X/$a.obj; python3 -B $C/vtgate2.py $X/$a.obj 2>&1 | grep -v "^VTG_EXTRA" > $X/$x.txt; echo "===== $a, $x object" >> $2; cat $X/$x.txt >> $2; done
 v=$(tail -1 $X/new.txt); [ "$v" = "GATE2 OK" ] || { python3 $C/vtbetter.py $a $X/head.txt $X/new.txt $X/gone.tsv $X > $X/b.txt 2>&1; r=$?; echo "----- $a vtbetter rc $r" >> $2; cat $X/b.txt >> $2; v="$v / vtbetter rc $r"; }
 echo "$a  head: $(tail -1 $X/head.txt)  kit: $v  | $(grep -E '^ *0 ' $X/new.txt | tr '\n' ';')"; done | tee $2.sum; cat $2.sum $2 > $2.all; mv $2.all $2; rm $2.sum
