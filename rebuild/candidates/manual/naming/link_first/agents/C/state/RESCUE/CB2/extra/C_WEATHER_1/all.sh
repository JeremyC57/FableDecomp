# all.sh INC [ROWS]: HEAD's rows with the headers INC, against Fable.exe
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; R=$L/r/C_WEATHER_1; . $L/e.sh; S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; cd $S/wt_cb2_h; I=$1; shift
for a in ${@:-00b439c0 00b43720 00b43870 00b41770 00b3fc40 00b41a80 00b40260 00b40670 00b40bd0 00b412a0 00be6880 00be7d70 00beab40 00bf3860 00bf4570}; do
f=$(git ls-files rebuild/src/compiled | grep "_$a.cpp"); [ -f $R/e3/$a.cpp ] && f=$R/e3/$a.cpp
fl=$(python3 - $a <<'P'
import re,sys
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); i=ps.index("Address = '%s'"%sys.argv[1]); m=re.search(r"CompilerFlags = '([^']*)'",ps[i:ps.index('\n    }',i)])
print(' '.join(x for x in (m[1].split() if m else []) if x not in('/O2','/Oy','/W3')))
P
); [ -f $R/e3/$a.fl ] && fl=$(cat $R/e3/$a.fl)
timeout 110 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $f $R/v/a/$a.obj $fl -I$I -I$PWD/rebuild/include </dev/null 2>&1 | grep "error" | head -2 | cut -c1-200
[ -f $R/v/a/$a.obj ] || { echo "$a no object"; continue; }
n=$(grep -m1 "^// Leaf:" $f | sed 's/.*Leaf: *//;s/[?$]/\\&/g'); echo "$a [$fl] $(python3 $L/tools/bcmp.py $R/v/a/$a.obj "^$n=$a" 2>&1 | tail -1 | cut -c10-120)"
for p in PeekThemeId=00b43720 PeekThemeBlend=00b43870 PeekLandscapeHeight=00b439c0; do python3 $L/tools/bcmp.py $R/v/a/$a.obj "^\?${p%=*}@CEngineMap=${p#*=}" | grep -v "that fit: \[\]" | sed 's/^/      copy /' | cut -c1-80; done; done
