# bbtest.sh KIT ROWS...: compiles in/KIT/new/<row>.cpp and the landed row, prints changed sections and copies that differ (one.py), and the class table reading
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/n.sh; cd $W; K=$1; shift
for a in $*; do set -- $(python3 - $a <<'P'
import sys,os; sys.path[:0]=[os.environ['LT']+'/naming_batch']; import census_pairs as CP
e=CP.catalog('.')[sys.argv[1]]; print(e['Source'],e.get('CompilerFlags') or '')
P
); f=$1; shift; sed -E "s|\"\.\./src/compiled/00/../[A-Za-z0-9_]*_(00bace50)\.cpp|\"$L/in/$K/new/\1.cpp|" $L/in/$K/new/$a.cpp > $L/nv/bbx.cpp; sed 's|"\.\./src/compiled/|"'$W'/rebuild/src/compiled/|' $L/nv/bbx.cpp > $L/nv/bb_$a.cpp; nice -n 10 python3 -I $LT/c32x/fx/cc.py $L/nv/bb_$a.cpp $L/nv/bb_$a.obj $* 2>&1 | grep -v "^rc=0" | head -4; [ -f $L/nv/f_$a.obj ] || nice -n 10 python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$f $L/nv/f_$a.obj $* >/dev/null 2>&1
lf=$(grep -m1 "^// Leaf:" $L/in/$K/new/$a.cpp | awk '{print $3}'); [ -n "$lf" ] || lf=$(grep -P "^$a\t" rebuild/oracles/self_symbols.tsv | cut -f2 | head -1); C=$(dirname $(find $LT -name vtgate2.py | head -1)); echo "== $a leaf $lf | $(python3 $C/vtgate2.py $L/nv/bb_$a.obj | tail -1)"; python3 $C/vtgate2.py $L/nv/bb_$a.obj | grep BAD | grep -v GATE2 | head -5 | cut -c1-230; python3 -B $L/tools/one.py $L/nv/bb_$a.obj $L/nv/f_$a.obj $a "$lf" | cut -c1-230; done
