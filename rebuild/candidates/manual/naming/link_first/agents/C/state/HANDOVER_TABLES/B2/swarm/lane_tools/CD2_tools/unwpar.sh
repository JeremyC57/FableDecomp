# unwpar.sh KIT TREE: unwind rows (src/compiled/01) of every row of the kit whose own name changes (HAND.tsv owner = target); A's rule of 28 Dec 2026: they come along in the self_symbols lines
L=SCRATCH/lanes/CD2; K=$1; T=${2:-$L/tree}; D=$T/rebuild/src/compiled/01; n=0; m=0
c=$(grep -rliE "parent @ 0x00C4A3B0" $D | wc -l); echo "control: parent 0x00C4A3B0 has $c unwind rows"; [ $c -gt 0 ] || { echo "STOP the search finds nothing"; exit 1; }
for a in $(awk -F'\t' 'NR>1 && $1==$4{print $1}' $L/in/$K/HAND.tsv | sort -u); do for f in $(grep -rliE "(parent|of|parent function)[^0-9a-zA-Z]{0,4}(@ )?0x$a" $D); do r=$(basename $f .cpp); r=${r##*_}; n=$((n+1)); grep -q "^$r$" $L/in/$K/rows.txt || grep -q "^$r" $L/in/$K/HAND.tsv && w="in the kit" || { w="MISSING in the kit"; m=$((m+1)); }; echo "$a $r $w"; done; done
echo "unwind rows of renamed parents: $n, missing in the kit $m"
