#!/bin/bash
# tt.sh SRC ADDR [flags]: compile a trial text of try/ and print the graded copies that are not without an address
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1
o=${1%.cpp}.obj; rm -f $o; cd $W; nice -n 19 timeout 150 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $1 $o -I$L/v12/ui/inc -Irebuild/include ${@:3} | grep error
lf=$(grep -m1 -oP '^// Leaf: *\K\S+' $1); cd tools/decomp_pipeline/linux_lane/lane_tools; nice -n 19 python3 pk_all/pk_all.py $o $2 "--leaf=$lf" --tsv --class-tables | grep -v "^#\|^NOADDR" | cut -f1,3,5,6,7,8,9,10 | cut -c1-170
