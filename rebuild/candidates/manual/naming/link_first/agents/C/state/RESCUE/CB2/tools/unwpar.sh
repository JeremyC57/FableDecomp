# unwpar.sh KIT : unwind rows whose parent function is a renamed row of the kit (rule of A, 2026-12-28): all of them must be in the kit's in.txt / HAND lines. Reads wt_coord. Exit 1 when one is missing.
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; R=$L/r/$K; n=0; m=0; cd $S/wt_coord || exit 2
A=$(cat $R/new_names.tsv $R/HAND0.tsv 2>/dev/null | awk -F'\t' 'NF==2{print $1} NF==4&&$1==$4{print $1}' | sort -u); [ -n "$A" ] || { echo "UNWPAR $K no renamed row"; exit 0; }
for a in $A; do for f in $(grep -rliE "parent @ 0x$a" rebuild/src/compiled/01); do u=$(basename $f .cpp | grep -o '[0-9a-f]\{8\}$'); n=$((n+1)); if grep -q "$u" $R/in.txt || grep -q "^$u" $R/HAND0.tsv; then :; else m=$((m+1)); echo "MISSING $a $u"; fi; done; done
B=$(python3 -c "
import sys
own={};by={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip(chr(10)).split(chr(9))
    if len(q)>1: own[q[0]]=q[1]; by.setdefault(q[1],[]).append(q[0])
I=set(open('$R/in.txt').read().split())
for a in sys.argv[1:]:
    for x in by.get(own.get(a),[]):
        if x!=a and x not in I: print(a,x)
" $A); [ -z "$B" ] || { echo "$B" | sed "s/^/OLD NAME KEPT /"; m=$((m+$(echo "$B" | wc -l))); }
echo "UNWPAR $K renamed rows $(echo $A | wc -w) unwind rows of them $n missing $m"; [ $m = 0 ]
