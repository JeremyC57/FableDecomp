source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd $W; O=$L/v12/u3/op7
Y='??A?$map@W4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@U?$less@W4FRONTEND_SCREEN@@@std@@V?$allocator@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@5@@std@@QAEAAPAVCComponent@NUISystem@@ABW4FRONTEND_SCREEN@@@Z'
for a in "$@"; do rm -f $O/obj/$a.obj; nice -n 19 timeout 170 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $O/src/$a.cpp $O/obj/$a.obj -Irebuild/include > $O/obj/$a.log 2>&1 || grep -m2 error $O/obj/$a.log; echo "$a $(python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py "$Y" $O/obj/$a.obj $O/obj/0059b5d7.obj | tail -1)"; done
sed "s,v12/u3/',v12/u3/op7/'," $L/v12/u3/own.py > $O/own.py; python3 $O/own.py "$@" | cut -c1-150
for a in "$@"; do PYTHONPATH=$L/t python3 $L/t/usedcopies.py --all $O/obj $a | grep DIFF | cut -c1-130; done
