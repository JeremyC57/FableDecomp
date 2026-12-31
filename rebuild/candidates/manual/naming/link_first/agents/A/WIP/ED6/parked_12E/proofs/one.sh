a=$1; O=$2; T=$3; mkdir -p $O/one/$a; { cat $T/p3_pool.tsv; [ -n "$(tail -c1 $T/p3_pool.tsv)" ] && echo; grep -P "\t$a\t" $O/ep/p3_pool.tsv; } > $O/one/$a/pool.tsv
WITHHOLD=1 DPANCH=$T/dp_anchors.tsv nice -n 10 python3 -I -B $T/place.py $PWD $O/one/$a/pool.tsv $O/one/$a > $O/one/$a/log 2>&1
awk -F'\t' -v a=$a 'NR==1{for(i=1;i<=NF;i++)h[$i]=i} $h["init"]==a{print a,$h["identity"],$h["basis"],$h["X"],$h["walk"],$h["scope"],$h["egor_object"],$h["fablewin_object"]}' $O/one/$a/P3_IDENTITY.tsv
