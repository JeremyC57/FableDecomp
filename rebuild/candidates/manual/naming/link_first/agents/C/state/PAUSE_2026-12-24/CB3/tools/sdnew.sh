# sdnew.sh KIT: gate step 6b (strongdef_check.py), 4c, 4d on a built kit in a tree with the whole kit applied (stage files, new rows, tables); compiles the new rows and every thin row over a kit row
export CBW=""; source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/t.sh; cd $W; K=$1; D=$KITS/$K; O=$L/b/$K/_work/obj; X=$L/sd_$K; rm -rf $X; mkdir -p $X/own_head
R=$(tail -n +2 $D/OWNERS.tsv | cut -f1); for a in $R; do d=$X/lv/${a:0:2}/${a:2:2}/$a; mkdir -p $d; cp $O/$a.new.obj $d/$a.obj; cp $O/$a.head.obj $X/own_head/$a.obj; done
for a in $(grep . $D/ROWS.txt); do d=$X/lv/${a:0:2}/${a:2:2}/$a; mkdir -p $d; f=$(awk -F'\t' -v a=$a '$1""==a""{print $6}' $D/NEW_ROWS.tsv); fl=$(awk -F'\t' -v a=$a '$1""==a""{print $9}' $D/NEW_ROWS.tsv); python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$f $d/$a.obj $fl | tail -1; done
N1=$(grep . $D/ROWS.txt); echo $N1 $R | tr ' ' '\n' > $X/rows.txt
CENSUS_CACHE=$S/census/cache nice -n 10 python3 $LT/coordinator/kit/strongdef_check.py $D $X $N1 $R > $L/$K.sd.txt 2>&1; r=$?; tail -n 12 $L/$K.sd.txt | cut -c1-300
nice -n 10 python3 -I $LT/coordinator/kit/calltargets.py $D $X --exe "$FABLE_EXE" > $L/$K.4c.txt 2>&1; c=$?; grep '^BAD' $L/$K.4c.txt | head -5 | cut -c1-250; tail -1 $L/$K.4c.txt | cut -c1-250
nice -n 10 python3 -I $LT/coordinator/kit/rowdata.py $D $X --exe "$FABLE_EXE" > $L/$K.4d.txt 2>&1; e=$?; grep -E '^(DIFFERS|NOT READ|NO OBJECT)' $L/$K.4d.txt | head -5 | cut -c1-250; tail -1 $L/$K.4d.txt | cut -c1-250
mkdir -p $L/keep_$K; cp $X/OUTSIDE_COPIES.txt $L/keep_$K/ 2>/dev/null; echo "SD $K rc $((r+c+e)) (6b $r, 4c $c, 4d $e)"
