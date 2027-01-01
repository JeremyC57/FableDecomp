# run.sh ROW.. : make the tests of rows.d, run them with the new objects (must pass), then with HEAD's objects (must fail)
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; N1=$PWD; X=$S/keep/ED6/U3/tests; R=$N1/w/U3T; mkdir -p $R/st/on $R/hd/on $R/st/rebuild/tests $R/hd/rebuild/tests
. ./env1.sh; export W=$S/wt_ed2 FABLE_ROOT=$S/wt_ed2 FABLE_REPO=$S/wt_ed2 KEEP=$S/keep/ED7; cd $W
for a in "$@"; do f=$N1/w/USED3A/on/obj/$a.obj; [ $a = 009b7b10 ] && f=$N1/w/U3p/on/obj/$a.obj; cp $f $R/st/on/$a.obj; cp $N1/w/U3H/on/obj/$a.obj $R/hd/on/$a.obj; done
Z="$@"; G=""; for a in $Z; do e=$(ls $X/edited/*_${a}_test.cpp 2>/dev/null); if [ "$e" ]; then for q in st hd; do mkdir -p $R/$q/rebuild/tests/${a:0:2}/${a:2:2}; cp $e $R/$q/rebuild/tests/${a:0:2}/${a:2:2}/; done; else G="$G $a"; fi; done
[ "$G" ] && python3 $X/mktests.py $G | cut -c1-260; python3 $X/tt7.py $R/st "$@" 2>&1 | cut -c1-700
echo "--- HEAD's objects"; [ "$G" ] && python3 $X/mktests.py --head $G | grep "??" | cut -c1-200; python3 $X/tt7.py $R/hd "$@" 2>&1 | cut -c1-260
