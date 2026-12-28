S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_WEATHER_1; . $L/e.sh; S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; export S L; cd $S/wt_cb2_h
python3 $(ls $R/hc2.py $L/tmp/hc2.py 2>/dev/null | head -1) > $R/hc3.out 2>&1; echo HC_DONE >> $R/hc3.out
python3 $R/ctl.py 00b51f60 00b52090 00b52160 00b52dd0 00b54890 00b54e30 > $R/ctl_wea.out 2>&1; echo CTL_DONE >> $R/ctl_wea.out
