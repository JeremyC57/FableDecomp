#!/bin/bash
# dirty.sh: which files of the main folder are changed, and do they belong to the kit in the gate? Only reads.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
l=$(tail -1 $S/landq.log); echo "$l"; K=$(echo "$l" | awk '$3=="start"{print $2}'); cd /home/user/FableDecomp
git --no-optional-locks status --short --untracked-files=all | awk '{print $NF}' | sort > $S/oc/dirty.txt; echo "changed: $(wc -l < $S/oc/dirty.txt)"
[ -n "$K" ] && { (cd $S/wt_coord/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K/stage; find . -type f | sed 's|^\./||' | sort) > $S/oc/stg.txt; echo "not the kit's own:"; comm -23 $S/oc/dirty.txt $S/oc/stg.txt | grep -v "/batches/" | head -12; echo "check records: $(grep -c /batches/ $S/oc/dirty.txt)"; tail -1 $S/land_[ac]_$K.log | cut -c1-120; }
echo "wt_coord: $(git -C $S/wt_coord status --short | wc -l) changed"
