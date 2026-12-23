#!/bin/bash
# one low-priority worker that fills the shared residual census cache for landed rows without an entry
export S=/opt/fable_lane; source $S/wine/env.sh >/dev/null 2>&1
export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe" FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003 PYTHONDONTWRITEBYTECODE=1 FABLE_ROOT=$S/wt_coord CENSUS_TAG=main
cd $S/wt_coord; exec nice -n 19 python3 tools/decomp_pipeline/linux_lane/lane_tools/link_first/coordinator/census/drv.py 0 1 $S/sr/census_miss.txt
