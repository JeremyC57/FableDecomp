#!/usr/bin/env bash
# objcmp_g.sh <outdir> <gdir-head> <gdir-new> <paydir> <addr...>: HEAD v NEW object per row with objcmp2.py (head leaf from <paydir>/head, new leaf from <paydir>/new).
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF524
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
O=$1; GH=$2; GN=$3; P=$4; shift 4; mkdir -p $O; cd /home/user/FableDecomp
for a in "$@"; do
  h=$(ls $GH/$a/wd/*/*/$a/$a.obj); n=$(ls $GN/$a/wd/*/*/$a/$a.obj)
  lh=$(python3 -c "import json,sys;print(json.load(open(sys.argv[1]))['result']['authored'][0]['leaf'])" $P/head/$a/payload.json)
  ln=$(python3 -c "import json,sys;print(json.load(open(sys.argv[1]))['result']['authored'][0]['leaf'])" $P/new/$a/payload.json 2>/dev/null || echo "$lh")
  python3 -I -B $W/tools/objcmp2.py $h $n "$lh" "$ln" > $O/objcmp_$a.txt 2>&1
  echo "$a $(head -2 $O/objcmp_$a.txt | tr '\n' ' ') DEF:$(grep -c '^DEF' $O/objcmp_$a.txt) UND:$(grep -c '^UND' $O/objcmp_$a.txt) BODY:$(grep -c '^BODY_DIFF' $O/objcmp_$a.txt)"
done
