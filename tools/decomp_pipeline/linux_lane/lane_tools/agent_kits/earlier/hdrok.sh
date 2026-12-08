#!/bin/bash
while [ -e /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS ]; do sleep 60; done
# hdrok.sh <hdrcheck2 output>: per header, tokens that are not =same, excluding macros added by DEF5 (_DEF_VIRTUALS and DEF5 _ALLOC listed in gen/my_macros.txt)
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentDEF32
grep -ho 'FABLE_RETAIL_[A-Z0-9_]*' $A/HEADERS -r --include=*.h | sort -u > /dev/null
ls $A/gen/blocks | sed 's/\.txt$//' | sort -u > $A/gen/my_macros.txt
while read -r l; do h=$(echo "$l" | awk '{print $2}'); bad=$(echo "$l" | tr ' ' '\n' | grep '=' | grep -v '=same' | sed 's/=.*//' | grep -vxFf $A/gen/my_macros.txt | tr '\n' ' ')
 echo "$(echo $l | awk '{print $1}') $h ${bad:-OK}"; done < $1
