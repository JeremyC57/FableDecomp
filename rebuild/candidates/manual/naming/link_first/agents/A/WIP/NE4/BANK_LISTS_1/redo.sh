S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/NE4.env; export WINEPREFIX=$S/wine/prefix2; A=$(cat $L/treeA.path)
cp $A/rebuild/include/libpk/{PKCTRKeyedList,CCustomDriver,CDriverGroup,CStreamSoundBank}.h $L/bkT/rebuild/include/libpk/; python3 $KEEP/BANK_LISTS_1/headers.py $L/bkT || exit 1
cd $L/bkT; rm -f $L/bk/$1.obj; FABLE_ROOT=$L/bkT timeout 90 python3 -I $W/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $L/bk/$1.cpp $L/bk/$1.obj /O2 /Oy /W3 /EHsc 2>&1 | grep -E "error|rc=" | cut -c100-350| head
