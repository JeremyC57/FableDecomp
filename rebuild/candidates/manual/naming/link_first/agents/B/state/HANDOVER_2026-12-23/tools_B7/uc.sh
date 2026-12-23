#!/bin/bash
# uc.sh KDIR.. : B6's usedchg.py; new text p/ v HEAD text of the clone wt2, both through pk_all/one.py in hw with the row's flags
B=LANEROOT/p9_b7; source $B/env2; cd $B
for k in "$@"; do U=$B/$k/uc; mkdir -p $U/n $U/h
one(){ a=$1; G=$2; s=$3; mkdir -p $G; cp $s $G/$(basename $(ls $B/hw/rebuild/src/compiled/*/*/*_$a.cpp)); n=$G/$(basename $(ls $B/hw/rebuild/src/compiled/*/*/*_$a.cpp))
fl=$(sed -n 's#^// Flags:[[:space:]]*##p' $s | head -1); [ -z "$fl" ] && fl=$(python3 - $a <<'P'
import re,sys
p=open('LANEROOT/p9_b7/hw/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); b=p[p.index("Address = '%s'"%sys.argv[1]):].split('\n    }')[0]; m=re.search(r"CompilerFlags = '([^']*)'",b); print(m[1] if m else '')
P
); fl=$(echo "$fl" | sed 's#^/O2 /Oy /W3 *##'); (cd $B/hw; FABLE_ROOT=$B/hw timeout 110 nice -n 19 python3 -I -B $LT/pk_all/one.py $n $a $G $fl > $G/out 2>&1); }
for a in $(cat $B/$k/A.txt); do [ $B/$k/p/$a.cpp -ot $U/n/$a/out ] || one $a $U/n/$a $B/$k/p/$a.cpp; [ -f $U/h/$a/out ] || { [ -f $W/rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp ] 2>/dev/null; one $a $U/h/$a $(ls $W/rebuild/src/compiled/*/*/*_$a.cpp); }; done
echo "== $k"; python3 -I LANEROOT/sr/usedchg.py "$U/n/{}/out" "$U/h/{}/out" $(cat $B/$k/A.txt) | cut -c1-240; done
