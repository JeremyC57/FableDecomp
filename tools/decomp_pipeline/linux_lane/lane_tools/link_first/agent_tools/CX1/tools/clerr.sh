#!/bin/bash
R=$(realpath $1)
source /tmp/claude-0/s/998039617953/scratchpad/p9_cx1/env.sh; export FABLE_ROOT=$S/p9_cx1/proot; mkdir -p $(dirname $R)/w; cd $FABLE_ROOT && nice python3 -B $S/p9_cx1/tools/clerr.py $R | grep -E "error|warning C4" | head -${2:-8}
rm -rf $(dirname $R)/w
