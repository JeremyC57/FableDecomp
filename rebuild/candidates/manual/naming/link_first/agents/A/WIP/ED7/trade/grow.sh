#!/bin/bash
# grow.sh LIST OUT : each row of LIST (addr:Name) alone on top of the eleven
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh
for x in $(cat $1); do a=${x%%:*}; for m in 1 ""; do r=$(ALLY=1 NOY=1 MORE=$m EXTRA=$x N=3 bash $L/trade/try.sh g +FABLE_RETAIL_CTHING_HASTC_FORCEINLINE 2>&1); own=$(grep "^$a " <<< "$r" | cut -c1-90); bad=$(grep -E "^00[0-9a-f]+ (NEQ|not)" <<< "$r" | grep -v "^$a" | cut -c1-8 | tr '\n' ' '); cop=$(grep -c "^  " <<< "$r"); err=$(grep -m1 "error" <<< "$r" | cut -c1-150); echo "$x more=$m | $own | others wrong: $bad | copies $cop | $err"; [ -n "$own" ] && grep -q " EQ " <<< "$own" && break; done; done > $2
echo DONE >> $2
