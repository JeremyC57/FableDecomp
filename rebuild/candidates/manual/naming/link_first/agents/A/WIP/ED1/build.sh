#!/bin/bash
# build.sh KIT KEEPFOLDER "subject" : census entries for the rows, then run_kit.sh; last line BUILDDONE
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED1.env
bash $KEEP/census_fill.sh "$2"; bash $KEEP/run_kit.sh "$1" "$2" "$3"; echo BUILDDONE
