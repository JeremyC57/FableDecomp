#!/bin/bash
# sl.sh WHAT...: A's srclines.py on FableWin.pdb (a header line = inline; the class's .cpp in line order = strong)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd $S/wt_coord; timeout 110 python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/srclines.py "$S/pdb/debug tlc/FableWin.pdb" "$S/pdb/debug tlc/FableWin.exe" ghidra_out/fablewin_obj_functions.tsv "$@" 2>&1 | cut -c1-${CUT:-230}
