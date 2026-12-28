# the landed tests whose preprocessed text changes through the kit's headers, built and run with the kit's headers
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_FILLINSERT_1
cat $L/tmp/eq/C_FILLINSERT_1/E?.tsv | awk -F'\t' '$2=="test"{print $1,$5}' | sort
