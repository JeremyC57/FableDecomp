#!/usr/bin/env bash
# objcmp_all.sh <outdir> <addr...>: HEAD (non-strict grade, work/g/head0) v NEW (work/g/new) object per definer: objcmp.py, leaf from the new payload.
W=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF520
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
O=$1; shift; mkdir -p $O; cd /home/user/FableDecomp
for a in "$@"; do
  h=$(ls $W/work/g/head0/$a/wd/*/*/$a/$a.obj); n=$(ls $W/work/g/new/$a/wd/*/*/$a/$a.obj)
  leaf=$(python3 -c "import json,sys;print(json.load(open(sys.argv[1]))['result']['authored'][0]['leaf'])" $W/work/pay/new/$a/payload.json)
  python3 -I -B $W/tools/objcmp.py $h $n "$leaf" > $O/objcmp_$a.txt 2>&1
  echo "$a $(head -2 $O/objcmp_$a.txt | tr '\n' ' ') DEF:$(grep -c '^DEF' $O/objcmp_$a.txt) UND:$(grep -c '^UND' $O/objcmp_$a.txt) BODY:$(grep -c '^BODY_DIFF' $O/objcmp_$a.txt)"
done
