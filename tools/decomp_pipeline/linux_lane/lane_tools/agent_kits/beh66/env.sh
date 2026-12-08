export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
export A=$S/w23/agentBEH66
export W=$S/w23/wt_BEH66
export T=$W/tools/decomp_pipeline/linux_lane/lane_tools
export HDRCHECK_STUBS=$A/stubinc
while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done   # BEH11: every grade / compile / land_check waits on the landing lock
export PATH=$A/nogit:$PATH   # BEH22: naming_status calls git rev-parse; agents never run git
