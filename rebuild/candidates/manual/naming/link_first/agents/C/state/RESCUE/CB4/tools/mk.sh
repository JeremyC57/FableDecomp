# mk.sh KIT KITTSV MODEL EDITCMD [build options]: prep, edit, build in $W; the kit goes to $KITS/KIT
source ${ENVF:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/e.sh}; cd $W; K=$1; T=$2; M=$3; E=$4; shift 4; D=$L/b/$K; rm -rf $D; mkdir -p $D
git checkout -q -- rebuild; [ -z "$(git status --porcelain -- rebuild)" ] || { echo dirty; exit 1; }
nice -n 10 python3 $N/respell_batch.py prep $T $D ${FC:+--cache $FC} || exit 1
bash -c "$E" || { echo EDIT_FAILED; exit 1; }
nice -n 10 python3 $N/respell_batch.py build $T $D ${FC:+--cache $FC} --kit-id $K ${M:+--model $M} "$@" || { echo BUILD_FAILED; exit 1; }
git diff -- rebuild > $D/_work/edits.patch
rm -rf $KITS/$K; mkdir -p $KITS/$K; (cd $D && tar cf - --exclude=_work .) | tar xf - -C $KITS/$K; mkdir -p $KITS/$K/logs; echo BUILT $K
