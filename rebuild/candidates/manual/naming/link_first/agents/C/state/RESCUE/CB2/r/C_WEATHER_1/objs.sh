# objs.sh : e/*.obj of the 18 rows (two files + 0x00B40670; thin rows: the parent's object, their text is one #include of it)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_WEATHER_1; . $L/e.sh; S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; cd $S/wt_cb2_h; rm -f $R/e/*.obj
c() { timeout 200 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $R/e/$1.cpp $R/e/$1.obj $2 -I$R/inc -I$PWD/rebuild/include </dev/null 2>&1 | grep error; }
c 00b3f5e0 /d2inlT1283; c 00b40670 /d2inlT403; c 00b51f60
for a in 00b3fc40 00b40260 00b40bd0 00b412a0 00b41770 00b41a80 00b41c30 00b43720 00b43870 00b439c0; do cp $R/e/00b3f5e0.obj $R/e/$a.obj; done
for a in 00b52090 00b52160 00b52dd0 00b54890 00b54e30; do cp $R/e/00b51f60.obj $R/e/$a.obj; done; ls $R/e/*.obj | wc -l
for a in 00b3f5e0 00b40670 00b51f60; do echo "== $a"; python3 $L/r/C_PGUI_1/unres.py $R/e/$a.obj | cut -c1-140; done
