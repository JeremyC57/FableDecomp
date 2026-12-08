#!/bin/bash
# rgcmp.sh <rgdir>: per address in every chunk: head vs new verdict line, then objcmp of the row object (and test object if present)
source /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w23/agentBEH66/tools/env.sh
D=$1
for c in $D/chunk_??; do k=$(basename $c); [ -f $D/vland_new_$k.log ] || continue
  for a in $(cat $c); do
    vh=$(grep -E "^$a " $D/vland_head_$k.log | awk '{print $2,$3}' | head -1); vn=$(grep -E "^$a " $D/vland_new_$k.log | awk '{print $2,$3}' | head -1)
    oh=$(find $D/lvw_head_$k -path "*/$a/$a.obj" | head -1); on=$(find $D/lvw_new_$k -path "*/$a/$a.obj" | head -1)
    if [ -n "$oh" ] && [ -n "$on" ]; then s=$(python3 $A/tools/objcmp.py $oh $on | tail -1); else s="NOOBJ"; fi
    th=$(find $D/lvw_head_$k -path "*/$a/$a.t.obj" | head -1); tn=$(find $D/lvw_new_$k -path "*/$a/$a.t.obj" | head -1)
    if [ -n "$th" ] && [ -n "$tn" ]; then ts=$(python3 $A/tools/objcmp.py $th $tn | tail -1 | sed 's/SUMMARY //'); else ts="notestobj"; fi
    echo -e "$a\thead=$vh\tnew=$vn\t$s\ttest:$ts"
  done
done
