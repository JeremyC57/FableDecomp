# cchk.sh KIT : all comment checks on r/KIT/e and inc
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/$1; export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"; cd $S/wt_cb2_g; NEW=$R/new_names.tsv python3 $L/tools/sigcmt.py $S/wt_cb2_g - $R/e/*.cpp; python3 $L/tools/ptrcmt.py $R/e/*.cpp | grep -v " 0 wrong"; python3 $L/tools/cmtstale.py $R/e/*.cpp $R/inc/engine/*.h; python3 $L/tools/retbytes.py $R/e/*.cpp; python3 $L/tools/thinflags.py $1
grep -n "scaffold\|Fidelity" $R/e/*.cpp | grep -v "Fidelity: scaffolding, not retail" | sed 's#.*/##' | head
