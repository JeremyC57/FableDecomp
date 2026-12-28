# cc2.sh SRC.cpp OUT.obj [flags]
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_ALIVESLOT_1; . $L/e.sh; cd /tmp/claude-0/s/912842151751/scratchpad/wt_cb2_h; R=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ALIVESLOT_1; s=$1; o=$2; shift 2; rm -f $o
timeout 100 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $s $o "$@" -I$R/inc -I$PWD/rebuild/include </dev/null 2>&1 | grep -v "^rc=0\|warning" | cut -c1-260 | head -12
