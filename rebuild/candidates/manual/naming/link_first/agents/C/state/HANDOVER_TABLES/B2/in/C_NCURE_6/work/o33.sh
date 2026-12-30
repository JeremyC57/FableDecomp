source SCRATCH/lanes/CB3/ht.sh; S=SCRATCH; source $S/wine/env.sh >/dev/null 2>&1; N=$L/nc6; mkdir -p $N/o33; cd $W
for a in $(cat $N/out33.txt); do s=$(ls rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp); f=$(python3 - $a <<'P'
import re,sys
t=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); b=re.search(r"Address = '%s'.*?\n    \}"%sys.argv[1],t,re.S)[0]; m=re.search(r"CompilerFlags = '([^']*)'",b); print(m[1] if m else '')
P
); nice -n 19 python3 -I $LT/c32x/fx/cc.py $s $N/o33/$a.obj $f >/dev/null 2>&1 || echo "FAIL $a"; done
