S=SCRATCH; L=$S/lanes/CB3; N=$L/nx1; I=$L/in/C_NTEXT_1
python3 $S/swarm/copiesonly.py $I/rows.txt $S/wt_cb3_t $I/src $1 $1 - - --hand $I/HAND.tsv --retail > $I/logs/retail.tsv 2> $N/retail.err; echo rc $?; tail -1 $N/retail.err
