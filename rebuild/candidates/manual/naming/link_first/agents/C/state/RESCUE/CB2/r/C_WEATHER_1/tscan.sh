# tscan.sh ROW SRC "N .." [extra defs]
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_WEATHER_1; . $L/e.sh; S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; cd $S/wt_cb2_h; a=$1; f=$2; [ -f "$f" ] || f=$(git ls-files rebuild/src/compiled | grep "_$a.cpp")
n=$(grep -m1 "^// Leaf:" $f | sed 's/.*Leaf: *//;s/[?$]/\\&/g')
for t in $3; do o=$R/v/a/ts_${a}_$t.obj; x=/d2inlT$t; [ $t = 0 ] && x=; timeout 110 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $f $o $x $4 -I${INC:-$R/inc3} -I$PWD/rebuild/include </dev/null 2>&1 | grep error | head -1
echo "$a T$t $(python3 $L/tools/bcmp.py $o "^$n=$a" 2>&1 | tail -1 | cut -c10-60)"; rm -f $o; done
