#!/bin/bash
# tt.sh ROWS.. : writes the tests and runs those of the rows
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; K=$S/keep/ED6; python3 $K/e/tLEFT1.py || exit 1; echo "$@" | tr ' ' '\n' > w/LEFT1/tt.rows
NAMES1_T=tt nice -n 10 python3 -B testchk.py w/LEFT1/tt.rows w/LEFT1/on/obj w/LEFT1/tt.tsv w/LEFT1 2>&1 | cut -c1-1500; cut -c1-700 w/LEFT1/tt.tsv | grep -v "PASS"
