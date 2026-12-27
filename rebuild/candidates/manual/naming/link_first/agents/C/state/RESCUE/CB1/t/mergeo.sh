#!/bin/bash
# mergeo.sh NEW KIT O1 O2: one draft folder v12/NEW out of two (no common row or header, checked); desc.py is written with both D tables
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=${1:?} K=${2:?} A=${3:?} B=${4:?}; cd $L/v12 || exit 1
[ -e $N ] && { echo "$N exists"; exit 1; }
c=$( (sort $A/all.lst; sort $B/all.lst) | sort | uniq -d; (cd $A/inc; ls */*.h; cd ../../$B/inc; ls */*.h) | sort | uniq -d); [ -n "$c" ] && { echo "COMMON: $c"; exit 1; }
mkdir -p $N/src $N/inc $N/obj $N/obj_old $N/nt
for o in $A $B; do cp -a $o/src/. $N/src/; cp -a $o/inc/. $N/inc/; cp -a $o/obj/. $N/obj/; cp -a $o/obj_old/. $N/obj_old/; done
for f in comp.sh compold.sh go.sh hand.sh copies.py link.py own.py tabchk.py slots.py maylist.py; do [ -f $A/$f ] && sed "s#v12/$A\b#v12/$N#g; s#\b$A rows#$N rows#; s#inclcheck.py $A#inclcheck.py $N#; s#rawname_$A#rawname_$N#; s#/$A/#/$N/#g" $A/$f > $N/$f; done
rm -rf "$L/v12/$N/src/compiled"; cat $A/all.lst $B/all.lst > $N/all.lst; cat $A/handrun.out $B/handrun.out > $N/handrun.out; cat $L/pm/rawname_$A.out $L/pm/rawname_$B.out > $L/pm/rawname_$N.out; cat $L/pm/tabchk_$A.out $L/pm/tabchk_$B.out > $L/pm/tabchk_$N.out
python3 - $N $K $A $B <<'P'
import sys,re
N,K,A,B=sys.argv[1:]
def D(o): t=open(o+'/desc.py').read(); i=t.index('\nD={')+4; j=t.index('}\nwith open',i); return t,t[i:j]
t,a=D(A); _,b=D(B); t=t.replace('{'+a+'}','{'+a+',\n   '+b+'}'); t=re.sub(r"K='C_OPENTAB_\d'","K='%s'"%K,t).replace('/v12/'+A,'/v12/'+N).replace('rawname_'+A,'rawname_'+N)
open(N+'/desc.py','w').write(t)
P
echo "merged $N: $(wc -l < $N/all.lst) rows, $(cd $N/inc; ls */*.h | wc -l) headers; left names:"; grep -ln "\b$A\b\|\b$B\b" $N/*.py $N/*.sh
