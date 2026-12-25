# one.sh VAR ROW...
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; X=$L/v12/u4/w7; H=$(ls -d $L/v12/kt/head_*); cd $H; export FABLE_ROOT=$H; v=$1; shift
for a in "$@"; do fl=$(grep -A25 "Address = '$a'" -i rebuild/build_candidates.ps1 | grep -m1 CompilerFlags | sed "s/.*= '\(.*\)'/\1/"); rm -f $X/o/$a.$v.obj
 nice -n 19 timeout 170 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $X/$v/$a.cpp $X/o/$a.$v.obj -I$X/inc $fl > $X/o/$a.$v.log 2>&1; echo "$a $v $fl $(ls -s $X/o/$a.$v.obj 2>&1 | cut -c1-8)"; grep error $X/o/$a.$v.log | head -3; done
