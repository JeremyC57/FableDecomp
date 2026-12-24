# mk.sh KIT KITTSV MODEL EDITCMD [build options]: prep, edit, build in $W; the kit goes to $KITS/KIT
source ${ENVF:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/e.sh}; cd $W; K=$1; T=$2; M=$3; E=$4; shift 4; D=$L/b/$K; rm -rf $D; mkdir -p $D
git checkout -q -- rebuild; [ -z "$(git status --porcelain -- rebuild)" ] || { echo dirty; exit 1; }
if [ -s $L/in/$K/PREBUILT ]; then   # PREBUILT: folder of a finished build of the same inputs (in/KIT) by the same respell_batch.py, and its base; taken only while no file of the kit and no source changed since that base
  read -r PD PB < $L/in/$K/PREBUILT; H=$(cut -f1 $PD/FILES.tsv | grep ^rebuild/ | sort -u); [ -z "$(git diff --name-only $PB HEAD -- $H rebuild/include tools/decomp_pipeline/linux_lane/lane_tools/naming_batch)" ] || { echo "PREBUILT too old"; exit 1; }
  (cd $PD && tar cf - .) | tar xf - -C $D; bash -c "$E" || { echo EDIT_FAILED; exit 1; }; git diff -- rebuild > $D/_work/edits.patch
  rm -rf $KITS/$K; mkdir -p $KITS/$K; (cd $D && tar cf - --exclude=_work .) | tar xf - -C $KITS/$K; mkdir -p $KITS/$K/logs; echo "BUILT $K from $PD"; exit 0
fi
nice -n 10 python3 $N/respell_batch.py prep $T $D ${FC:+--cache $FC} || exit 1
bash -c "$E" || { echo EDIT_FAILED; exit 1; }
nice -n 10 python3 $N/respell_batch.py build $T $D ${FC:+--cache $FC} --kit-id $K ${M:+--model $M} "$@" || { echo BUILD_FAILED; exit 1; }
git diff -- rebuild > $D/_work/edits.patch
rm -rf $KITS/$K; mkdir -p $KITS/$K; (cd $D && tar cf - --exclude=_work .) | tar xf - -C $KITS/$K; mkdir -p $KITS/$K/logs; echo BUILT $K
