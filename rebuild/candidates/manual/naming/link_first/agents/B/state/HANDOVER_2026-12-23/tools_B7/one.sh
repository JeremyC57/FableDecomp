export FABLE_ROOT=${HW:-$W}; cd ${HW:-$W}; f=$(ls rebuild/src/compiled/*/*/*_$1.cpp); fl=$(python3 - $1 <<'P'
import re,sys
p=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); i=p.lower().index("address = '%s'"%sys.argv[1]); b=p[i:i+1500].split('\n    }')[0]; m=re.search(r"CompilerFlags = '([^']*)'",b); print(' '.join(x for x in (m[1] if m else '').split() if x not in('/O2','/Oy','/W3')))
P
); timeout 100 nice -n 10 python3 -I $LT/c32x/fx/cc.py $f $2/$1.obj $fl >/dev/null 2>&1 || echo "FAIL $1"
