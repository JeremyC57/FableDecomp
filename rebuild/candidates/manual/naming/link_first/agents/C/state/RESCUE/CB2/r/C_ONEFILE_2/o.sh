S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_ONEFILE_2; . $L/e.sh; S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; cd $S/wt_cb2_h; n=$1; shift
python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $R/v/$n.cpp $R/v/$n.obj "$@" -I$R/inc -I$PWD/rebuild/include </dev/null 2>&1 | grep error
