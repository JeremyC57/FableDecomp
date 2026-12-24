#!/bin/bash
# tabkit.sh KIT : overlay tree (hard links + stage), then tabcheck.py over all rows of the kit; summary only
source $S/wine/env.sh; export WINEPREFIX=$S/wine/prefix2; cd $S/wt_coord/rebuild; T=$S/oc/tree; [ -d $T ] && rm -r /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/oc/tree; mkdir -p $T; cp -rl include src $T/
K=$S/wt_coord/rebuild/candidates/manual/naming/link_first/agents/C/kits/$1; (cd $K/stage/rebuild; find include src -type f) | while read f; do mkdir -p $T/$(dirname $f); rm -f $T/$f; cp $K/stage/rebuild/$f $T/$f; done
R=$(grep -oE '^[0-9a-f]{8}' $K/rows.txt); (setsid timeout 50 wine cmd /c exit >/dev/null 2>&1 </dev/null)
[ -n "$ROWS" ] && R="$ROWS"
FL="${FL:-/O2 /Oy /W3}" setsid timeout -k 3 ${LIM:-95} python3 $S/lfc/tabcheck.py $1 $R > $S/oc/$1.txt 2>&1 </dev/null
echo "rows $(echo $R | wc -w), compiled with a table: $(grep slots $S/oc/$1.txt | cut -c1-8 | sort -u | wc -l)"; tail -1 $S/oc/$1.txt
grep -E -A6 " slots " $S/oc/$1.txt | awk "/ slots /{f=(\$5!=\$7)} f" | cut -c1-170
