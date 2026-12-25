S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; A=$2; n=$3
bash $L/r/trn.sh $K tryv.out $A; echo "$n $(grep "^$A" $L/r/$K/tryv.out | cut -c1-60)"
