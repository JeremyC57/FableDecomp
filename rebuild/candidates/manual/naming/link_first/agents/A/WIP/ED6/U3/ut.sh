# ut.sh NAME PARENT ROW.. : trial unit, compiles only the parent, lists its strong functions and differing used copies
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; K=$S/keep/ED6; D=w/$1; [ "$NOGEN" ] || { rm -rf $D; mkdir $D; python3 $K/U3/unit.py $D "${@:2}"; cp $D/rows $D/allrows; }; echo $2 > $D/rows
bash $K/L1/tc.sh $D | cut -c1-400; python3 $K/UI/ownfull.py $D -v > $D/own.txt; grep "strong\|STRONG" $D/own.txt | cut -c1-170; python3 $K/UI/tab.py $D | grep "^own\|^data" | cut -c1-190
