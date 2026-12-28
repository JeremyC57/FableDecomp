S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$L/r/C_HOMENAME_4; R=$K; . $L/e.sh; S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; export S L; cd $S/wt_cb2_h
for a in 00819440 00b95fa0 00b967c0 0082e280; do python3 $K/gen.py $a; python3 $K/ctl.py $a | grep -v "^flags"; done; echo TS_DONE
