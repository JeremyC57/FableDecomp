# uctrial.sh KIT LST: usedcopies.py over the NEW trial objects v12/kt/obj/KIT/ROW.n.obj (usedcopies wants ROW.obj); prints the lines that count, NOOBJ included
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; K=$1; T=$L/pm/uct_$K; rm -rf "${T:?}"; mkdir -p $T
for f in $L/v12/kt/obj/$K/*.n.obj; do b=$(basename $f .n.obj); ln -s $f $T/$b.obj; done
cd $S/wt_coord; W=$S/wt_coord FABLE_ROOT=$S/wt_coord nice -n 19 python3 $L/t/usedcopies.py $T $2 > $L/pm/uc_$K.out 2>&1
echo "$K lines $(wc -l < $L/pm/uc_$K.out) NOOBJ $(grep -c NOOBJ $L/pm/uc_$K.out) NONAME $(grep -c NONAME $L/pm/uc_$K.out) DIFF $(grep -c DIFF $L/pm/uc_$K.out)"; grep "DIFF\|NONAME" $L/pm/uc_$K.out | cut -c1-220
