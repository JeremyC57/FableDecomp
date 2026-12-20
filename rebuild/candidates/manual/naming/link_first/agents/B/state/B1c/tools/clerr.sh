#!/bin/bash
R=$(realpath $1)
source /tmp/claude-0/s/990992108023/scratchpad/p9_b1c.env; export FABLE_ROOT=$S/p9_b1c/proot; mkdir -p $(dirname $R)/w; cd $FABLE_ROOT && nice python3 -B $S/p9_b1c/tools/clerr.py $R | grep -E "error|warning C4" | head -${2:-8}
