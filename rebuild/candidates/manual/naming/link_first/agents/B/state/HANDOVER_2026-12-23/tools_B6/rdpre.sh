# rdpre.sh ROWSDIR OBJDIR : gate step 4d (rowdata.py of FullDecomp, copy in rd/) on trial objects <addr>.obj; ROWSDIR/rows.txt
P=LANEROOT/p9_b6; cd ${W:-$P/wt3}; python3 -I $P/rd/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/rowdata.py $1 $2 --exe /opt/fable_retail/Fable.exe
