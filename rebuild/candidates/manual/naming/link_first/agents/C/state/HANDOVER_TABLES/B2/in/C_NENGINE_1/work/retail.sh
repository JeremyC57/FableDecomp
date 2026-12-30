# retail.sh h|n [ROWFILE]
S=SCRATCH; X=$S/lanes/CB3/ne1; [ -f $X/HAND.tsv ] || printf 'owner\told\tnew\ttarget\n' > $X/HAND.tsv
s=$X/src; [ $1 = h ] && s=$X/head
python3 $S/swarm/copiesonly.py ${2:-$X/rows0.txt} $S/wt_cb3_t $s $X/obj/$1 $X/obj/$1 - - --tables $S/wt_cb3_t --hand $X/HAND.tsv --retail > $X/retail_$1.tsv 2> $X/retail_$1.err
grep -vP '\tEQUAL|^EQUAL' $X/retail_$1.tsv | cut -c1-600; tail -1 $X/retail_$1.err
