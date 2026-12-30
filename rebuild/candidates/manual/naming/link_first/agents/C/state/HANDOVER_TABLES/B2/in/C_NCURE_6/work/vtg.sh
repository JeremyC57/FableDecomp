# vtg.sh [DIR]: VT_GONE.tsv of 006604eb measured as the gate does: emitters compiled from the reading tree (or the kit's own object), vtgate2, vtbetter
source SCRATCH/lanes/CB3/ht.sh; S=SCRATCH; source $S/wine/env.sh >/dev/null 2>&1; I=$L/in/C_NCURE_6; O=${1:-$L/nv/vtp/C_NCURE_6}; X=$L/nc6/vtem; rm -rf $X; mkdir -p $X; cd $W; LC=$LT/coordinator
export FABLE_ROOT=$W; for a in $(python3 $LC/vtbetter.py --emitters 006604eb $I/VT_GONE.tsv); do o=$O/n/$a.obj; if [ ! -f $o ]; then o=$X/$a.obj; s=$(ls rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp); f=$(python3 - $a <<'P'
import re,sys
t=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); b=re.search(r"Address = '%s'.*?\n    \}"%sys.argv[1],t,re.S)[0]; m=re.search(r"CompilerFlags = '([^']*)'",b); print(m[1] if m else '')
P
); nice -n 19 python3 -I $LT/c32x/fx/cc.py $s $o $f; echo "cc $a rc $? flags [$f]"; fi; python3 -B $LC/vtgate2.py $o > $X/vt_$a.txt; cat $X/vt_$a.txt; done
cp $O/h/006604eb.obj $X/head.obj; VTB_HEAD_OBJ=$X/head.obj python3 $LC/vtbetter.py 006604eb $O/h/006604eb.obj.vt $O/n/006604eb.obj.vt $I/VT_GONE.tsv $X; echo "vtbetter rc $?"
