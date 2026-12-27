S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2
for K in "$@"; do for f in $(find $L/r/$K/ov/src/ -name "*.cpp"); do a=$(basename $f .cpp); a=${a##*_}; cp $L/r/$K/e/$a.cpp $f; done; rm -f $L/r/$K/ov/include/engine/*.h; cp $L/r/$K/inc/engine/*.h $L/r/$K/ov/include/engine/
flock $L/../trial.lock bash $L/r/$K/t.sh; bash $L/r/copychk.sh $K > $L/r/$K/copychk.txt 2>&1; echo SK2 $K done $(date +%T) >> $L/r/sk2.out; done
