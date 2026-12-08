# envnl.sh: env.sh without the landing-lock wait (read-only steps only: no compile / grade / land_check)
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
export A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66 W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/wt_BEH66
export T=$W/tools/decomp_pipeline/linux_lane/lane_tools HDRCHECK_STUBS=$A/stubinc PATH=$A/nogit:$PATH
