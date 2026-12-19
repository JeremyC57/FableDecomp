#!/bin/bash
source /tmp/claude-0/s/998039617953/scratchpad/p8_mc2.env; cd $FABLE_P5_WORK; export FABLE_HDR_OVERLAY=$FABLE_P5_WORK/ny/hdro
L='?Main@CNymph@CQ_HobbeCaveScript@NScript@@EAEXXZ'; f=$1; shift
python3 tools/q2.py D93C30 $f $L --len 7386 --flags "$@" > ${f%.cpp}.q 2>&1; head -1 ${f%.cpp}.q; grep -A3 "error C" ${f%.cpp}.q | head -10
python3 tools/nd.py ${f%.cpp}.q -s -q | tail -1
