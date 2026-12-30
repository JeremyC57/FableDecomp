# sd6.sh: step 6b with the lane's unchanged scripts on the trial objects: hn/sd6b_t.py (tree wt_cb3_t, the head of the kit) and tools/sd6b.py (tree wt_gen)
S=SCRATCH; L=$S/lanes/CB3; rm -f $L/nc6/ck6b/*
( source $L/ht.sh; source $S/wine/env.sh; T=$S/wt_cb3_t; export S=SCRATCH W=$T FABLE_ROOT=$T FABLE_REPO=$T LT=$T/tools/decomp_pipeline/linux_lane/lane_tools ORPHAN_CACHE=$L/d1/orphan_cache
nice -n 19 python3 $L/hn/sd6b_t.py C_NCURE_6 > $L/nc6/ck6b/sd6b_t.out 2>&1; cp $L/r/C_NCURE_6.6b.txt $L/nc6/ck6b/t.6b.txt; cp $L/r/C_NCURE_6.STRONGDEF.txt $L/nc6/ck6b/t.STRONGDEF.txt; cp $L/r/C_NCURE_6.6bout.txt $L/nc6/ck6b/t.6bout.txt
W=$S/wt_gen; export W FABLE_ROOT=$W FABLE_REPO=$W LT=$W/tools/decomp_pipeline/linux_lane/lane_tools; nice -n 19 python3 $L/tools/sd6b.py C_NCURE_6 > $L/nc6/ck6b/sd6b.out 2>&1; cp $L/r/C_NCURE_6.6b.txt $L/nc6/ck6b/g.6b.txt; cp $L/r/C_NCURE_6.6bout.txt $L/nc6/ck6b/g.6bout.txt )
echo END > $L/nc6/ck6b/done
