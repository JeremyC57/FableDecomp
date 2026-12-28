S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$L/r/C_ONEFILE_2; R=$K; . $L/e.sh; S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; export S L; cd $S/wt_cb2_h
for a in ${@:-$(cat $R/in.txt)}; do python3 $R/gen.py $a; python3 $R/ctl.py $a | grep -v "^flags\|^CONTROLS 0"; done; echo TS_DONE
