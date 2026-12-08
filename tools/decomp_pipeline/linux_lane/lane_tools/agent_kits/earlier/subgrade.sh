#!/bin/bash
# subgrade.sh <run> <tag> <addr...>: regenerate the run's new payload, filter to the given rows, strict grade into runwork/<run>_work/lvw_<tag>
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF4; W=$S/w23/wt_DEF4; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; r=$1; tag=$2; shift 2; R=$A/runs/$r; K=$A/runwork/${r}_work
cd $W; while [ -e $S/LANDING_IN_PROGRESS ]; do sleep 60; done
for a in "$@"; do o=$(clang++ -fsyntax-only -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -I $A/HEADERS -I $W/rebuild/include -isystem $S/wine/vc71rtm/include $R/rows/$a.cpp 2>&1); [ -n "$o" ] && { echo "CLANG FAIL $a"; echo "$o"|head -5; exit 1; }; done
python3 $A/gen/mkrun_payload.py $R >/dev/null
python3 - $K/new/payload.json $K/$tag.json "$@" <<'P'
import json,sys
d=json.load(open(sys.argv[1])); w=set(sys.argv[3:]); d["result"]["authored"]=[e for e in d["result"]["authored"] if e["address"] in w]; json.dump(d,open(sys.argv[2],"w"),indent=1)
P
rm -rf $K/lvw_$tag
env FABLE_ROOT=$W FABLE_HDR_OVERLAY=$A/HEADERS LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$K/lvw_$tag timeout 1500 python3 -u $T/vland.py $K/$tag.json $K/head/oracle.tsv --recheck-landed > $K/grade_$tag.txt 2>&1
echo "EXIT $?" >> $K/grade_$tag.txt
for a in "$@"; do lf=$(python3 -c "import json;print({e['address']:e['leaf'] for e in json.load(open('$K/$tag.json'))['result']['authored']}['$a'])"); o=$(find $K/lvw_$tag -name $a.obj|head -1)
  [ -n "$o" ] && python3 $T/pk_all/pk_all.py $o $a --tsv --merge-anon --fold-eg --leaf="$lf" > $K/pk_${tag}_$a.tsv 2>&1
  echo "$a $(grep -E "^$a +[A-Z_]+ +(PASS|FAIL|-)" $K/grade_$tag.txt | grep -v WARN | awk '{print $2,$3}') NEQ=$(grep -cw NEQ $K/pk_${tag}_$a.tsv 2>/dev/null) leafrefNEQ=$(awk -F'\t' '$1=="NEQ"&&$8=="y"' $K/pk_${tag}_$a.tsv 2>/dev/null | wc -l)"; done
