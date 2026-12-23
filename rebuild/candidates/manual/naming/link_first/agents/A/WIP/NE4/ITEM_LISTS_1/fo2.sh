# fo2.sh ADDR... : old objects from $L/treeO (the tree before the edits of ITEM_LISTS_1) to $L/fa/ADDR.o.obj
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/NE4.env; export WINEPREFIX=$S/wine/prefix2; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; : > $L/fo2.log; O=$L/treeO
for a in "$@"; do g=$(cd $W; python3 $L/fl.py $a); cd $O; FABLE_ROOT=$O timeout 90 python3 -I $T/c32x/fx/cc.py $(ls rebuild/src/compiled/*/*/*_$a.cpp) $L/fa/$a.o.obj $g 2>&1 | grep -v "^rc=0" | head -8; done >> $L/fo2.log 2>&1; echo "## END" >> $L/fo2.log
