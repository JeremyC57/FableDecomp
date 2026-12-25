# prekit.sh KIT|FOLDER.. : before a build: retire.py (landed rows outside the kit with another name for a home of the kit) + CB4's callkit.py (call sites of the renamed homes in Fable.exe) on the inputs
# KIT = a folder of lanes/CB2/r; or an absolute FOLDER with in.txt (rows, one per line) and HAND0.tsv (address, old name, new name; tab-separated)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e_g.sh; export L LT; cd $S/wt_cb2_g
for K in "$@"; do case $K in */*) R=${K%/};; *) R=$L/r/$K;; esac; N=P_$(basename $R); python3 $L/r/retire.py $K; T=$L/ck; mkdir -p $T/in/$N; ln -sfn $S/lanes/CB4/r $T/r; cp $R/in.txt $T/in/$N/rows.txt; awk -F'\t' 'NF>2{print $1 "=" $3}' $R/HAND0.tsv > $T/in/$N/names.txt
sed "s#^L='.*lanes/CB4/'#L='$T/'#" $S/lanes/CB4/r/callkit.py > $T/callkit_$N.py; TREE_AT_HEAD=$S/wt_cb2_g nice -n 12 python3 $T/callkit_$N.py $N; done; echo PREKIT_DONE
