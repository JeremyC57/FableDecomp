#!/bin/bash
source /tmp/claude-0/s/998039617953/scratchpad/wine/env.sh
export FABLE_ROOT=/tmp/claude-0/s/998039617953/scratchpad/wt_census FABLE_VC71_VS2003=/tmp/claude-0/s/998039617953/scratchpad/wine/vc71rtm_vs2003
cd /tmp/claude-0/s/998039617953/scratchpad/wt_census
python3 /tmp/claude-0/s/998039617953/scratchpad/census/drv.py $1 2 > /tmp/claude-0/s/998039617953/scratchpad/census/logs/w$1.out 2>&1
