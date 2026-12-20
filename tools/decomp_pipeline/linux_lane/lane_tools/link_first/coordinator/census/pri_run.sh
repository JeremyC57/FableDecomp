#!/bin/bash
set -e
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; C=$S/census; W=$S/wt_census; export S
OLD=$(git -C $W rev-parse HEAD); NEW=$(git -C /home/user/FableDecomp rev-parse HEAD)
if [ "$OLD" != "$NEW" ]; then git -C $W checkout -q --detach $NEW; python3 $C/inv.py $W $OLD $NEW $C/cache --apply; fi
echo "PRI HEAD $NEW"
cd $W; source $S/wine/env.sh
export FABLE_ROOT=$W FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003 CENSUS_OVERRIDE=$C/ovr.json CENSUS_TAG=pri-
python3 $C/drv.py 0 1 $1
echo "PRI_DONE"
