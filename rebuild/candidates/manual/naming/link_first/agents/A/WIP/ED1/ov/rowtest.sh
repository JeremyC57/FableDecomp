#!/bin/bash
# rowtest.sh ADDR... : compiles and runs the tests of the worktree's rows as they stand (recheck.py + vland_par.py, not strict): one line per row
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED1.env; . $KEEP/ov.env; export GATE_JOBS=1 ORPHAN_JOBS=1; cd $W; T=tools/decomp_pipeline/linux_lane/lane_tools; D=$L/rowtest; rm -r "$D" 2>/dev/null; mkdir -p $D/r
python3 $T/recheck.py $D/r --with-includers $* > $D/r.txt 2>&1 || tail -3 $D/r.txt
LANDVERIFY_CLEANUP_DIR=$D timeout 3000 nice -n 10 python3 -u $T/coordinator/kit/vland_par.py $D/r/payload.json $D/r/oracle.tsv --recheck-landed > $D/out.txt 2>&1 < /dev/null; grep -E '^[0-9a-f]{8} ' $D/out.txt | cut -c1-200
