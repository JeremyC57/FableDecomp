# ver.sh: final check of out/src with cl: own function against HEAD's object, new differing copies, vtgate2.py (gate step 6)
bash -c 'source $R2S/env.sh; python3 putout.py'
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/ht.sh; export L S FABLE_EXE HT=$L/ht; export W=$R2S/vt FABLE_ROOT=$R2S/vt FABLE_REPO=$R2S/vt GEN4_WT=$R2S/vt LT=$R2S/vt/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
rm -f $R2S/out/try.tsv; time nice -n 19 python3 $R2S/tools/tabver.py $R2S/out/rows.txt $R2S/out/src $R2S/out/try.tsv; echo VERDONE
