# w.sh SRC INC FLAGS.. : the weather file against its six rows + the copy of 00b439c0
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_WEATHER_1; . $L/e.sh; S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; cd $S/wt_cb2_h; f=$1; I=$2; shift 2; o=$R/v/a/w$$.obj
timeout 200 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $f $o "$@" -I$I -I$PWD/rebuild/include </dev/null 2>&1 | grep "error" | head -5
for p in 'RenderParticle\|x=0' ; do :; done
grep "^// Leaf" $f | sed 's/.*Leaf: *//' >/dev/null
python3 $L/tools/bcmp.py $o '^\?PeekLandscapeHeight@CEngineMap=00b439c0' 2>&1 | tail -1 | cut -c1-100
for a in 00b51f60 00b52090 00b52160 00b52dd0 00b54890 00b54e30; do n=$(grep -m1 "^// Leaf:" $(git ls-files rebuild/src/compiled | grep _$a.cpp) | sed 's/.*Leaf: *//;s/@@.*/@@/;s/[?$]/\\&/g'); python3 $L/tools/bcmp.py $o "^$n=$a" 2>&1 | tail -1 | cut -c1-100; done; rm -f $o
