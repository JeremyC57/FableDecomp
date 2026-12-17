#!/bin/bash
# cmp.sh SYM A.obj B.obj -> last line
S=/tmp/claude-0/s/998039617953/scratchpad; python3 $S/wt_p4c10/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py "$1" $2 $3 | grep -v "^  reloc" | tr '\n' ' '; echo
