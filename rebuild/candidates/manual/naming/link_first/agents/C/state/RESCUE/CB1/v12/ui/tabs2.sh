source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd $W
for a in $(cat $L/v12/C_UITABLES_2.lst); do for o in obj_old obj; do echo "## $a $o"; nice -n 19 python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/vtgate2.py $L/v12/ui/$o/$a.obj 2>&1; done; done
