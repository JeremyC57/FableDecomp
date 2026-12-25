# strong.sh: gate step 6b on the objects of ver.sh
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/ht.sh; export L S FABLE_EXE HT=$L/ht; export W=$R2S/vt FABLE_ROOT=$R2S/vt FABLE_REPO=$R2S/vt GEN4_WT=$R2S/vt LT=$R2S/vt/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
export CENSUS_CACHE=/tmp/claude-0/s/912842151751/scratchpad/census/cache; nice -n 19 python3 $R2S/tools/strong.py
