# fo.sh ADDR... : (worktree at HEAD, clean) compile each row to $L/fa/ADDR.o.obj; log $L/fo.log
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/NE4.env; export WINEPREFIX=$S/wine/prefix2; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W; : > $L/fo.log
for a in "$@"; do FABLE_ROOT=$W timeout 90 python3 -I $T/c32x/fx/cc.py $(ls rebuild/src/compiled/*/*/*_$a.cpp) $L/fa/$a.o.obj $(python3 $L/fl.py $a) 2>&1 | grep -v "^rc=0" | head -8; done >> $L/fo.log 2>&1; echo "## END" >> $L/fo.log
