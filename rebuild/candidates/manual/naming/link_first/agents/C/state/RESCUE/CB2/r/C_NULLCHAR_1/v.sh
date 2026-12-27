# v.sh NAME.. : compile v/NAME.cpp and list the functions of the object with their sizes
. $L/e.sh; cd $S/wt_cb2_h
for n in "$@"; do timeout 100 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $R/v/$n.cpp $R/v/$n.obj $Y -I$R/inc -I$PWD/rebuild/include $X > $R/v/$n.log 2>&1; echo "--- $n $(grep -m2 error $R/v/$n.log | cut -c1-300)"; python3 $L/tools/objdis.py $R/v/$n.obj '.' </dev/null 2>/dev/null | grep '^== ' | cut -c1-150 | grep -E "${F:-.}"; done
