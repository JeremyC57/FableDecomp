#!/bin/bash
# lmpre.sh WORKDIR DRAFT.cpp... : local_models.py on drafts BEFORE a build (from B4's tools/lmpre.sh). Address = last 8 hex digits in the file name.
# Reads wt_coord only; writes WORKDIR/lm. "0 new models, OK" is the wanted result.
S=<S>; W=$(realpath -m "$1"); shift; case $W in HOME/*|$S/wt_coord*|<S>) echo "LMPRE STOP: work folder $W"; exit 1;; esac
rm -rf "$W/lm"; mkdir -p "$W/lm/stage"; n=0
for d in "$@"; do a=$(basename "$d" .cpp | grep -oE '[0-9a-f]{8}$') || { echo "LMPRE STOP: no address in $d"; exit 1; }
 f=$(git --no-optional-locks -C $S/wt_coord ls-files "rebuild/src/compiled/*_$a.cpp" | head -1); [ -n "$f" ] || { echo "no HEAD file $a (new row?)"; continue; }
 mkdir -p "$W/lm/stage/$(dirname $f)"; cp "$(realpath "$d")" "$W/lm/stage/$f"; n=$((n+1)); done
cd $S/wt_coord && python3 -I tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py "$W/lm" HEAD | sed 's#rebuild/src/compiled/##'; echo "lmpre: $n drafts read"
