source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; X=$L/v12/u4/w7; H=$(ls -d $L/v12/kt/head_*); cd $H; export FABLE_ROOT=$H
for v in h a b; do for a in 0044c72b 005ad571 005b76d1 005b8743 005ce0e6 005d1f0c; do
 fl=$(grep -A25 "Address = '$a'" -i rebuild/build_candidates.ps1 | grep -m1 CompilerFlags | sed "s/.*= '\(.*\)'/\1/"); rm -f $X/o/$a.$v.obj
 nice -n 19 timeout 170 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $X/$v/$a.cpp $X/o/$a.$v.obj $fl > $X/o/$a.$v.log 2>&1; echo "$a $v $fl $(ls -s $X/o/$a.$v.obj 2>&1 | cut -c1-8) $(grep -c error $X/o/$a.$v.log)"
done; done; echo GODONE
