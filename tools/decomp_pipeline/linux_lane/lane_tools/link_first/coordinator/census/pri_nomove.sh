#!/bin/bash
# priority pass at the census worktree's current HEAD (does not move it; safe while final.sh runs)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; C=$S/census; W=$S/wt_census; export S
cd $W; source $S/wine/env.sh
export FABLE_ROOT=$W FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003 CENSUS_OVERRIDE=$C/ovr.json CENSUS_TAG=pri-
echo "PRI at $(git rev-parse --short HEAD)"; python3 $C/drv.py 0 1 $1; echo PRI_DONE
