#!/bin/bash
# snapmake.sh : makes lanes/ED2/snap again (removed 1 January 2027 to save 1.1 GB; only tc.sh, hdproof.sh and the trials of a kit need it): src, include, oracles, tests and the catalog of wt_ed2, tools and ghidra_out as links
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; P=$S/lanes/ED2/snap; mkdir -p $P/rebuild; ln -sfn $S/wt_ed2/tools $P/tools; ln -sfn $S/wt_ed2/ghidra_out $P/ghidra_out
[ -d $P/.git ] || git init -q $P; python3 -B $S/keep/ED6/snapsync.py; cp $S/wt_ed2/rebuild/build_candidates.ps1 $P/rebuild/; bash $S/keep/ED6/flagsync.sh | tail -1 | cut -c1-200
