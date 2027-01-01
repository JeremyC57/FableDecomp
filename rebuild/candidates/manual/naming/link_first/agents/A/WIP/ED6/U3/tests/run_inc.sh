# run_inc.sh ROW.. : the tests that hold the row's text (incl/ROW.h); with the stage's text (must pass), then with HEAD's (must fail)
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; N1=$PWD; X=$S/keep/ED6/U3/tests; R=$N1/w/U3T
mkdir -p $R/st/rebuild/include $R/st/rebuild/src; cp -r $N1/w/USED3A/rebuild/src/. $R/st/rebuild/src/
. ./env1.sh; export W=$S/wt_ed2 FABLE_ROOT=$S/wt_ed2 FABLE_REPO=$S/wt_ed2 KEEP=$S/keep/ED7; cd $W
python3 $X/mktests_inc.py "$@" | cut -c1-260; rm -f $(for a in "$@"; do echo $R/st/on/$a.obj $R/hd/on/$a.obj; done); python3 $X/tt7.py $R/st "$@" 2>&1 | cut -c1-500
echo "--- HEAD's text"; python3 $X/mktests_inc.py --head "$@" | grep "??" | cut -c1-200; python3 $X/tt7.py $R/hd "$@" 2>&1 | cut -c1-260
