#!/bin/bash
# syncsrc.sh <run>: mirror rows/<a>.cpp to <run>/src/compiled/<aa>/<bb>/<HEAD file name> so thin rows' `#include "../src/compiled/..."` (resolved via HOVL=<run>/HEADERS) read the run's version
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/envr.sh
R=$1; rm -rf $R/src
for f in $R/rows/*.cpp; do a=$(basename $f .cpp); h=$(cd $W/rebuild/src/compiled && ls */*/*_$a.cpp | head -1); mkdir -p $R/src/compiled/$(dirname $h); cp $f $R/src/compiled/$h; done
