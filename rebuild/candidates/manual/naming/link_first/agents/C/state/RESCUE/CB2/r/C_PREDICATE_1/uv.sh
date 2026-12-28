. /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; export S L; cd $S/wt_cb2_h
for r in 00ef6f40:uv 00ef6fe0:uv2 00ef7060:uv2; do export RW=${r%:*}; python3 $L/tools/uvar1.py C_PREDICATE_1 $RW $L/r/C_PREDICATE_1/${r#*:}.py 2>&1 | tail -8 | cut -c1-500; done
