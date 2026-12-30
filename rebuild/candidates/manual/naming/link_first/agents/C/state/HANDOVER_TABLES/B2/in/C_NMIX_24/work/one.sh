# one.sh ROW FILE TAG [flags] : a trial text of one row, compiled in ov/n's include tree -> obj/x/ROW.TAG.obj, own function and differing copies against Fable.exe
source SCRATCH/lanes/CD2/nm24/env.sh; cd $X; mkdir -p obj/x out/x; r=$1; f=$2; t=$3; shift 3; d=$(ls $N/rebuild/src/compiled/${r:0:2}/${r:2:2}/*_$r.cpp); q=$(dirname $d)/try_$t.cpp; cp $f $q; rm -f obj/x/$r.$t.obj
[ $# -gt 0 ] || set -- $(python3 -c "
import re;p=open('$T/rebuild/build_candidates.ps1',encoding='utf-8-sig').read();b=p[p.index(\"Address = '$r'\"):];b=b[:b.index('}')];m=re.search(r\"CompilerFlags = '([^']*)'\",b);c={q[0]:q[3].strip() for q in (l.split('\t') for l in open('$I/CATALOG_EDITS.tsv')) if len(q)>3 and q[1]=='CompilerFlags'};print(c.get('$r',m[1] if m else ''))")
(cd $N && FABLE_ROOT=$N FABLE_REPO=$N W=$N C32X_CC_TIMEOUT=80 python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/${q#*compiled/} $X/obj/x/$r.$t.obj "$@" 2>&1 | grep -i "error" | head -5); rm -f $q; [ -f obj/x/$r.$t.obj ] || { echo "$r $t NO OBJECT"; exit 1; }
python3 cmp1.py $r obj/x/$r.$t.obj $t
