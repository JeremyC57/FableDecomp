#!/bin/bash
R=$(realpath $1)
source $S/p9_b1.env; export FABLE_ROOT=$S/p9_b1/proot; mkdir -p $(dirname $R)/w; cd $FABLE_ROOT && nice python3 -B $S/p9_b1/tools/clerr.py $R | grep -E "error|warning C4" | head -${2:-8}
