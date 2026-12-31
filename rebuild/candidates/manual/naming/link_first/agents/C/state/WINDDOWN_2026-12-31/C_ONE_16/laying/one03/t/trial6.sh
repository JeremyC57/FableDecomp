#!/bin/bash
# trial6.sh KIT LST OLDDIR NEWDIR: gate step 6 (class tables) and vtleft.py on trial objects, before the build. OLDDIR/ROW.obj = HEAD's text, NEWDIR/ROW.obj = the new text; k/KIT/kitfiles/VT_GONE.tsv is read.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?}; T=$L/t6_$N; mkdir -p $T/own_head $T/kit/$N; rm -f $T/*.txt
cp $2 $T/kit/$N/rows.txt; cp $L/k/$N/kitfiles/VT_GONE.tsv $T/kit/$N/ 2>/dev/null
for a in $(cat $2); do mkdir -p $T/lv/${a:0:2}/${a:2:2}/$a; ln -sf $4/$a.obj $T/lv/${a:0:2}/${a:2:2}/$a/$a.obj; ln -sf $3/$a.obj $T/own_head/$a.obj; done
KITS=$T/kit nice -n 19 bash $L/v12/one03/t/step6.sh $N $T; python3 $L/v12/one03/t/vtleft.py $T/kit/$N/VT_GONE.tsv $2 "$T/own_head/{a}.obj" "$T/lv/{b}/{c}/{a}/{a}.obj"
