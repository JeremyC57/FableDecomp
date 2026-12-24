#!/bin/bash
# pin.sh : pins the assert names of every header the worktree changes (pin_asserts.py against HEAD's texts)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/ED1.env; . $KEEP/ov.env; cd $W; O=$L/inc_head; H=$(git diff --name-only -- rebuild/include | sed 's#rebuild/include/##')
for h in $H; do mkdir -p $O/$(dirname $h); git show HEAD:rebuild/include/$h > $O/$h; done
[ -z "$H" ] || python3 tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/pin_asserts.py $O rebuild/include $H
