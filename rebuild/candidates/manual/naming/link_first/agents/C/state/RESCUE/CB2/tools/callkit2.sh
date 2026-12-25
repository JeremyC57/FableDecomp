# callkit2.sh KIT : CB4's callkit.py (unchanged code) on my kit layout: a folder with in/KIT/{rows,names}.txt and a link to its r/
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; K=$1; T=$L/ck; mkdir -p $T/in/$K; ln -sfn $S/lanes/CB4/r $T/r
grep -oE '^[0-9a-f]{8}' $KITS/$K/OWNERS.tsv $KITS/$K/SELF_SYMBOLS.tsv -h | sort -u > $T/in/$K/rows.txt; awk -F'\t' '$1 ~ /^[0-9a-f]{8}$/ && !s[$1]++{print $1 "=" $2}' $KITS/$K/OWNERS.tsv $KITS/$K/SELF_SYMBOLS.tsv > $T/in/$K/names.txt
sed "s#^L='.*lanes/CB4/'#L='$T/'#" $S/lanes/CB4/r/callkit.py > $T/callkit_$K.py; TREE_AT_HEAD=$S/wt_coord nice -n 12 python3 $T/callkit_$K.py $K
