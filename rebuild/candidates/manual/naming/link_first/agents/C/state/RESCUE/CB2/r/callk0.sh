# callk0.sh KIT : callkit.py on a draft kit (before the build): rows = r/KIT/in.txt, names = HAND0.tsv (column 3)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; K=$1; R=$L/r/$K; T=$L/ck; mkdir -p $T/in/D_$K; ln -sfn $S/lanes/CB4/r $T/r
cat $R/in.txt > $T/in/D_$K/rows.txt; awk -F'\t' '$1 ~ /^[0-9a-f]{8}$/{print $1 "=" $3}' $R/HAND0.tsv > $T/in/D_$K/names.txt
sed "s#^L='.*lanes/CB4/'#L='$T/'#" $S/lanes/CB4/r/callkit.py > $T/callkit_D_$K.py; TREE_AT_HEAD=$S/wt_coord nice -n 12 python3 $T/callkit_D_$K.py D_$K
