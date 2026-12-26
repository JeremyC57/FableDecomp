# headobj.sh ADDR.. : (clean $W) compile the row's HEAD text to $L/head/ADDR.obj
export FABLE_ROOT=$W; mkdir -p $L/head; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
for a in "$@"; do f=$(git ls-files "rebuild/src/compiled/*_$a.cpp"); g=$(python3 $L/tools/fl.py $a); rm -f $L/head/$a.obj; timeout 60 nice -n 10 python3 -I $T/c32x/fx/cc.py $f $L/head/$a.obj $g 2>&1 | grep -v "^rc=0" | head -3; [ -s $L/head/$a.obj ] || echo "NO OBJ $a"; done
