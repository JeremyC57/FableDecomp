#!/bin/bash
# trkruns.sh <label> <run>...: tracker after the runs' tables (mkafter) AND their row sources replaced (so new // Leaf: lines count)
A=$S/w23/agentDEF32; l=$1; shift; src=""
for r in "$@"; do for f in $A/runs/$r/rows/*.cpp; do a=$(basename $f .cpp); p=$(cd $W; find rebuild/src/compiled -name "*_$a.cpp"); src="$src $p=$f"; done; done
rp=""; for r in "$@"; do rp="$rp $A/runs/$r"; done; args=$(python3 $A/gen/mkafter.py $A/x/aft_$l $rp | tail -1)
python3 $A/gen/trk.py $A/x/trk_$l $args $src > $A/x/trk_$l.log 2>&1
