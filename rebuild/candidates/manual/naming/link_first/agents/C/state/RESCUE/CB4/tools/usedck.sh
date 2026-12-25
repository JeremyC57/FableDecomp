# usedck.sh KIT: CB1's usedcopies.py (homes from the class table slots too) on the kit's new objects, and on the HEAD ones for comparison; prints the used differing copies and whether HEAD had them
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/ht.sh; K=$1; T=$S/lanes/CB1/t; O=$L/b/$K/_work/obj; D=$L/uck_$K; rm -rf $D; mkdir -p $D/new $D/head
tail -n +2 $L/b/$K/OWNERS.tsv | cut -f1 > $D/rows; for r in $(cat $D/rows); do cp $O/$r.new.obj $D/new/$r.obj; cp $O/$r.head.obj $D/head/$r.obj 2>/dev/null; done
for w in new head; do (cd $W; W=$W PYTHONPATH=$L/tools/nn:$T FABLE_EXE=$FABLE_EXE nice -n 10 python3 $L/tools/nn/usedcopies.py $D/$w $D/rows > $D/$w.txt 2>&1; echo "$w rc $? lines $(wc -l < $D/$w.txt)"); done
cut -c1-230 $D/new.txt | head -40; rm -rf $D/new $D/head
echo NONAME lines; grep -P '\tNONAME\t' $D/new.txt | cut -c1-260 | head -30
