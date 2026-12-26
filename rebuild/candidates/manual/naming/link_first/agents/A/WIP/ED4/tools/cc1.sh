# cc1.sh SRC ADDR OBJ : compile SRC (any place) with the row's catalogue flags
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED4.env; rm -f $3; timeout 90 nice -n 10 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $1 $3 $(python3 $L/tools/fl.py $2) 2>&1 | grep -v "^rc=0" | head -8
