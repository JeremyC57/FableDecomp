S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_WEATHER_1; . $L/e.sh; S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; cd $S/wt_cb2_h
P=('^\?ClipBoxToLand=00b52dd0' '^\?RenderRain@=00b54890' '^\?RenderSnow@=00b54e30')
I=$R/v/s/inc; rm -rf $I; cp -r $R/inc $I
python3 - $I <<'P'
import sys,re
I=sys.argv[1]+'/engine/'; m=open(I+'CEngineMap.h',encoding='latin-1').read(); w=open(I+'CEngineWorldMap.h',encoding='latin-1').read()
k='#ifdef FABLE_RETAIL_CENGINEMAP_PEEK_FORCEINLINE'; assert m.count(k)==2 and w.count(k)==2,(m.count(k),w.count(k))
m=m.replace(k,'#ifdef PA',1).replace(k,'#ifdef PB',1); w=w.replace(k,'#ifdef PC',1).replace(k,'#ifdef PD',1)
open(I+'CEngineMap.h','w',encoding='latin-1').write(m); open(I+'CEngineWorldMap.h','w',encoding='latin-1').write(w)
P
for s in $1; do f=; for c in $(echo $s | grep -o '[A-D]'); do f="$f /DP$c"; done
timeout 110 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $R/v/pf1.cpp $R/v/s/$s.obj $f -I$I -I$PWD/rebuild/include </dev/null 2>&1 | grep "error" | head -2
echo "== $s"; python3 $L/tools/bcmp.py $R/v/s/$s.obj "${P[@]}" | cut -c1-60; done
