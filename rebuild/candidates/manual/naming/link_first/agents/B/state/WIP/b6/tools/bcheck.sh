# bcheck.sh KDIR "BINDERS" "SYM~HOME ..." : selection and comdat_cmp of the named symbols in landed objects against the kit's homes
source ${B6ENV:-/opt/fable_lane/p9_b6.env}; cd $S/p9_b6; K=$1
for a in $2; do f=$(find $W/rebuild/src/compiled/00/${a:2:2} -name "*_$a.cpp"); echo "$f $a"; done | timeout 110 xargs -P3 -L1 bash tools/try.sh >/dev/null 2>&1
for a in $2; do o=$(find try -maxdepth 2 -path "*_${a}_$a/$a.obj" | head -1); [ -z "$o" ] && { echo "$a no object"; continue; }
 python3 tools/syms.py $o | while read k s; do for p in $3; do m=${p%%~*}; h=${p##*~}; case "$s" in *"$m"*) ho=$(find try -maxdepth 2 -path "*/${h}_$h/$h.obj" | head -1); [ -z "$ho" ] && ho=$(find try -maxdepth 2 -path "*_${h}_$h/$h.obj" | head -1); r=-; [ $k != U ] && r=$(python3 $W/$LT/coordinator/kit/comdat_cmp.py "$s" $o $ho 2>&1 | tail -1 | cut -c1-60); echo "$a $k $h $r";; esac; done; done; done
