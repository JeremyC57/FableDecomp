#!/bin/bash
# build.sh KIT KEEPFOLDER "subject" : census entries for the rows, then run_kit.sh; last line BUILDDONE
unset GIT_DIR GIT_WORK_TREE GIT_INDEX_FILE GIT_OPTIONAL_LOCKS   # never the scratch copy of ov.env
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED4.env
bash $L/tools/census_fill.sh "$2"; bash $L/tools/run_kit.sh "$1" "$2" "$3"; echo BUILDDONE
