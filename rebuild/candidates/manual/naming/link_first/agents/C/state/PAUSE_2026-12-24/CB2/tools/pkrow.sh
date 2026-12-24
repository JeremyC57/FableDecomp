# pkrow.sh KIT : pk_all of every built row (run_KIT/pk/pk_<row>.tsv), in the kit's tree; prints the NEQ copies
source ${CB2_ENV:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh}; cd $W; K=$1; O=$L/w_$K/$K/_work/obj; mkdir -p $L/run_$K/pk
cat $KITS/$K/SELF_SYMBOLS.tsv $KITS/$K/OWNERS.tsv | cut -f1,2 | sort -u -k1,1 | grep -E '^[0-9a-f]{8}' | while IFS=$'\t' read a lf; do python3 -I -B $LT/pk_all/pk_all.py $O/$a.new.obj $a --leaf="$lf" --tsv --nohome=rebuild/oracles/nohome_copies.tsv > $L/run_$K/pk/pk_$a.tsv 2>/dev/null; done
for f in $L/run_$K/pk/pk_*.tsv; do a=${f##*/pk_}; a=${a%.tsv}; awk -F'\t' -v a=$a '$2=="NEQ"{print a,"home",$3,"bytes",$6,"home bytes",$7,"used",$8 $9,$5,$10}' $f; done; echo "pkrow done $(ls $L/run_$K/pk/*.tsv | wc -l)"
