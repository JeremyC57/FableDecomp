S=SCRATCH; L=$S/lanes/CB3; N=$L/nc6; until [ -f $N/last.done ]; do sleep 5; done; rm -f $N/last2.done
( source $L/ht.sh; source $S/wine/env.sh; T=$S/wt_cb3_t; export S=SCRATCH W=$T FABLE_ROOT=$T FABLE_REPO=$T LT=$T/tools/decomp_pipeline/linux_lane/lane_tools ORPHAN_CACHE=$L/d1/orphan_cache
nice -n 19 python3 $L/hn/sd6b_t.py C_NCURE_6 > $N/ck6b_1/sd6b_t.out 2>&1; cp $L/r/C_NCURE_6.6b.txt $N/ck6b_1/t.6b.txt; cp $L/r/C_NCURE_6.STRONGDEF.txt $N/ck6b_1/t.STRONGDEF.txt )
echo END > $N/last2.done
