# try.sh OUT ROW...: compiles src/ROW.cpp in a link tree with every source and header of script1 laid over; HEAD objects from head/; tables (own.tsv names), used copies
OUT=$1; shift; source SDIR/lanes/CB3/ht.sh; P=$L/script1; T=$P/t; O=$P/try/$OUT; mkdir -p $O/n $T/rebuild
for x in BASE ghidra_out tools; do [ -e $T/$x ] || ln -s $L/ht/$x $T/$x; done
[ -d $T/rebuild/include ] || cp -as $L/ht/rebuild/include $L/ht/rebuild/src $L/ht/rebuild/oracles $L/ht/rebuild/manifest $T/rebuild/
for f in $P/hdr/*.h; do [ -f $f ] && cp --remove-destination $f $T/rebuild/include/engine/; done
for f in $P/src/*.cpp; do r=$(basename $f .cpp); cp --remove-destination $f $(ls $T/rebuild/src/compiled/${r:0:2}/${r:2:2}/*_$r.cpp); done
python3 - $* > $O/list <<'Q'
import sys,os; sys.path.insert(0,os.environ['N']); import census_pairs as CP; c=CP.catalog('.')
for r in sys.argv[1:]: print(r,'rebuild/src/compiled/'+c[r]['Source'].replace('\\','/'),' '.join(f for f in (c[r].get('CompilerFlags') or '').split() if f not in('none','(none)')))
Q
while read r p f; do (cd $T; FABLE_ROOT=$T W=$T timeout 120 python3 -I $LT/c32x/fx/cc.py $p $O/n/$r.obj $f </dev/null > $O/n/$r.log 2>&1); [ -f $O/n/$r.obj ] || { echo "$r NOT COMPILED"; grep -i ' error ' $O/n/$r.log | sed 's/.*rebuild.//' | cut -c1-200 | head -${ERR:-4}; continue; }
 VTG_EXTRA=$P/own.tsv python3 -B $LT/coordinator/vtgate2.py $O/n/$r.obj > $O/n/$r.vt 2>&1 </dev/null; g=$(tail -1 $O/n/$r.vt); [ "$g" = "GATE2 OK" ] || { echo "$r $g"; grep BAD $O/n/$r.vt | cut -c1-200 | head -5; }; done < $O/list
for x in n h; do D=$O/uk_$x; mkdir -p $D; for r in $*; do s=$O/n/$r.obj; [ $x = h ] && s=$P/head/$r.obj; [ -f $s ] && cp $s $D/$r.obj; done; printf '%s\n' $* > $O/uk.rows; PYTHONPATH=$S/lanes/CB1/t python3 $S/lanes/CB1/t/usedcopies.py --all $D $O/uk.rows > $O/uk_$x.txt 2>&1; done
grep DIFF $O/uk_n.txt | cut -f1,2,5,7 | sort > $O/a; grep DIFF $O/uk_h.txt | cut -f1,2,5,7 | sort > $O/b; echo "NEWDIFF $(comm -23 $O/a $O/b | wc -l) STAYS $(comm -12 $O/a $O/b | wc -l) GONE $(comm -13 $O/a $O/b | wc -l) NONAME $(grep -c NONAME $O/uk_n.txt)"; comm -23 $O/a $O/b | cut -c1-250; echo TRYDONE
