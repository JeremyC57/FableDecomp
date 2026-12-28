S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_WEATHER_1; . $L/e.sh; S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; cd $S/wt_cb2_h; rm -f $R/v2/00b51f60.obj
python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $R/v2/00b51f60.cpp $R/v2/00b51f60.obj -I$R/v2/inc -I$PWD/rebuild/include </dev/null 2>&1 | grep "error\|warn" | head
python3 $L/tools/bcmp.py $R/v2/00b51f60.obj 'ClipBoxToCamera@=00b51f60' 'ClipBoxToWeatherMask=00b52090' 'SetCommonP=00b52160' 'ClipBoxToLand=00b52dd0' '.RenderRain@=00b54890' '.RenderSnow@=00b54e30' | cut -c1-200
strings -a $R/v2/00b51f60.obj | grep -a "GetBank@CGraphicInfo@\|insert_overflow.*C3DVector\|Release@CGraphicFrameData"
