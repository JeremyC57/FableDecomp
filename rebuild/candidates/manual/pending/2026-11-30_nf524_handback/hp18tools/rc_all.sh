#!/usr/bin/env bash
# rc_all.sh <kind> <outdir> <addr...>: rowcheck.py per row object of work/g/<kind>/<a> (leaf / length from its payload / oracle).
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF524
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
K=$1; O=$2; shift 2; mkdir -p $O; cd /home/user/FableDecomp
PK=$K; [ "$K" = head0 ] && PK=head; [ -n "$PAYK" ] && PK=$PAYK
for a in "$@"; do
  o=$(ls $W/work/g/$K/$a/wd/*/*/$a/$a.obj 2>/dev/null | head -1); [ -z "$o" ] && { echo "$a NO_OBJ"; continue; }
  leaf=$(python3 -c "import json,sys;print(json.load(open(sys.argv[1]))['result']['authored'][0]['leaf'])" $W/work/pay/$PK/$a/payload.json)
  n=$(awk -F'\t' 'NR==2{print $3}' $W/work/pay/$PK/$a/oracle.tsv)
  timeout 900 python3 -I -B $W/tools/rowcheck.py $O/${a}_$K.json $a $o "$leaf" $n 2>&1 | cut -c1-600
done
