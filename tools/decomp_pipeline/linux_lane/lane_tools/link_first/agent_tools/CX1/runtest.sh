#!/bin/bash
# runtest.sh TEST.cpp ADDR [PATTERN] : run the test against tryc/<ADDR>/<ADDR>.obj (build it with tryc.sh first)
source $S/p9_cx1/env.sh; export FABLE_ROOT=${CXROOT:-$S/p9_cx1/proot_c}
t=$(realpath $1); a=$2; cd $FABLE_ROOT; nice python3 -B $S/p9_cx1/tools/runtest.py $t $FABLE_P5_WORK/tryc/$a/$a.obj "${3:-PASS}"
