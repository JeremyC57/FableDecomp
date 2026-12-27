# rg.sh OUT ADDR.. : grid, short summary
R=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3; O=$1; shift; bash $R/gen/heads.sh "$@" > $R/$O 2>&1; grep EQUAL $R/$O | cut -c1-110; grep COMPILE $R/$O | sort -u -k1,1 | cut -c1-400; grep DIFF $R/$O | awk '{print $1,$2,$4"/"$6}' | paste - - - - - -; grep -v "EQUAL\|COMPILE\|DIFF" $R/$O | tail -5
