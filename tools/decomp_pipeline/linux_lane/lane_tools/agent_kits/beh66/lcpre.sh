#!/bin/bash
# lcpre.sh <run>: land_check pre (real, then the no-claim copy) -> <run>/logs/land_check_pre{,_noclaim}.log
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
export PATH=${PATH//$A\/nogit:/}   # BEH22: land_check reads HEAD itself (git show, read-only, as the brief asks land_check to run)
R=$1; n=$(basename $R); cd $A; [ -d $R/HEADERS ] && export FABLE_HDR_OVERLAY=$R/HEADERS
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
timeout 1800 python3 -B $T/coordinator/land_check.py pre $R --claim BEH66 --work $A/lc/$n > $R/logs/land_check_pre.log 2>&1
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
rm -rf $A/lc/${n}_nc; timeout 1800 python3 -B $A/tools/land_check_noclaim.py pre $R --claim BEH66 --work $A/lc/${n}_nc > $R/logs/land_check_pre_noclaim.log 2>&1
echo done $n
