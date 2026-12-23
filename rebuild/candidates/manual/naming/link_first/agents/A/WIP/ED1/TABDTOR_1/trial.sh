#!/bin/bash
# trial.sh ADDR... : compile each row (one at a time), compare with retail, class table by vtgate2
. $S/lanes/ED1.env
for a in "$@"; do r=$(bash $KEEP/try.sh $a 2>&1); q=$(echo "$r" | grep -oE "[0-9]+ bytes (EQUAL|differs.*)" | head -1); [ -n "$q" ] || q="NO: $(echo "$r" | grep -E 'error|not emitted' | head -1 | cut -c1-150)"; g=$(W=$W timeout 200 python3 -B tools/decomp_pipeline/linux_lane/lane_tools/coordinator/vtgate2.py $L/try/$a.obj 2>&1 | grep -E "BAD" | head -2 | cut -c1-230 | tr '\n' '|'); echo "$a $q  ${g:-GATE2 ok}"; done; echo "## END"
