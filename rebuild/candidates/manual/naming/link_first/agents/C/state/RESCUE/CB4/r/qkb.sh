# qk.sh KIT ROW...: like qx.sh, but in an own folder qk/KIT with the kit's headers and changed units (thin rows on changed units work); several kits may run side by side
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; source $L/e.sh; export HT=$S/wt_cb4; K=$1; shift; cd $S/wt_cb4; T=$L/qk/$K/c; mkdir -p $T
[ $# -gt 0 ] || set -- $(ls $L/in/$K/src | sed 's/.cpp//')
for r in $*; do nice -n 19 python3 $L/tools/qk.py $K $r > $T/$r.out 2>&1; if grep -q SAME $T/$r.out; then head -1 $T/$r.out | cut -c1-120; lf=$(sed -n "s/^\/\/ Leaf: //p" $L/in/$K/src/$r.cpp); head -1 $T/$r.out | grep -qF "$lf" || echo "  OTHER FUNCTION, not $lf"; grep callee $T/$r.out | cut -c1-230; python3 $L/r/vt.py $T/$r.n.obj | grep "BAD\|SHORT\| slot" | cut -c1-170
(source $L/cb.sh; nice -n 19 python3 -I -B $LT/pk_all/pk_all.py $T/$r.n.obj $r "--leaf=$( (grep "^$r=" $L/in/$K/names.txt 2>/dev/null | cut -d= -f2-; sed -n 's/^\/\/ Leaf: //p' $L/in/$K/src/$r.cpp) | head -1)" --tsv --nohome=rebuild/oracles/nohome_copies.tsv --reach-vtables --class-tables | grep NEQ | cut -c1-200)
else echo "$r FAIL"; grep -v "copy\|GAINED" $T/$r.out | head -4 | cut -c1-500; fi; done
