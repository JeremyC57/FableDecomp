#!/bin/bash
# j2.sh TAG args : join2 with the shared GetTC form
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh
t=$1; shift; PYTHONPATH=$KEEP timeout 100 python3 $L/trade/join2.py $L/trade/j/$t +FABLE_RETAIL_CTHING_GETTC_EXPANDED "$@" | cut -c1-${C:-330}
