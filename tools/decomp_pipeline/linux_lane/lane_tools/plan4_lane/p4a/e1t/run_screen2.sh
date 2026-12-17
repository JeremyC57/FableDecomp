#!/bin/bash
source /tmp/claude-0/s/998039617953/scratchpad/p4a/vft2/env19.sh
for w in 0 1; do touch /tmp/claude-0/s/998039617953/scratchpad/p4a/e1t/scr2/screen_$w.tsv; python3 /tmp/claude-0/s/998039617953/scratchpad/p4a/e1t/tools/screen.py /tmp/claude-0/s/998039617953/scratchpad/p4a/e1t/elig_e.tsv /tmp/claude-0/s/998039617953/scratchpad/p4a/e1t/scr2 $w 2 > /tmp/claude-0/s/998039617953/scratchpad/p4a/e1t/scr2/log_$w.txt 2>&1 & done
wait
echo SCREEN_DONE
