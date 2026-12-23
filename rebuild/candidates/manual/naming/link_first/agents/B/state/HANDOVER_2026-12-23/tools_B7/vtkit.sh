#!/bin/bash
# vtkit.sh KDIR ADDR.. : vtnew.sh with the kit's own ??_7 lines (HAND.tsv) in the binding table, in hw; writes KDIR/VT_GONE.new for every table that is gone and has a renamed successor in the same object. hw's table is restored
B=LANEROOT/p9_b7; K=$1; shift; source $B/env2; H=$B/hw; V=$S/sr/vtfix; O=$K/vtk; mkdir -p $O; T=$H/rebuild/oracles/reloc_bindings.tsv; [ -f $O/table.head ] && { echo "table.head exists: another run"; exit 1; }; cp $T $O/table.head; trap 'mv $O/table.head $T' EXIT
python3 - $K $T <<'P'
import sys
K,T=sys.argv[1:]; L=open(T,errors='replace').read().rstrip('\n').split('\n'); h=[l.split('\t') for l in open(K+'/HAND.tsv').read().splitlines()[1:]]; v={(q[1],q[2],q[3]) for q in h if '??_7' in q[1]}
old={(o,t) for o,n,t in v}; L=[l for l in L if tuple(l.split('\t')[:2]) not in old]+['%s\t%s\t-'%(n,t) for n,t in sorted({(n,t) for o,n,t in v})]; open(T,'w').write('\n'.join(L)+'\n')
P
export W=$H VTG_HEAD_BINDINGS=$O/table.head; : > $K/VT_GONE.new
for a in "$@"; do python3 -B $V/vtgate2.py $K/hh/$a.obj > $O/h_$a.txt 2>&1; python3 -B $V/vtgate2.py $K/no/$a.obj > $O/n_$a.txt 2>&1
 if [ "$(tail -1 $O/n_$a.txt)" = "GATE2 OK" ]; then n=OK; else n="$(tail -1 $O/n_$a.txt)"; fi
 r=$(python3 -B $V/vtbetter.py $a $O/h_$a.txt $O/n_$a.txt "" 2>&1)
 echo "$r" | sed -n 's/.*STOP GONE \(??_7[^ ]*\) .*/\1/p' | while read t; do s=$(awk -F'\t' -v t="$t" '$2==t{print $3; exit}' $K/HAND.tsv); [ -n "$s" ] && printf '%s\t%s\t%s\t%s\n' $a "$t" $a "$s" >> $K/VT_GONE.new || echo "  gone without successor $a $t"; done
 r=$(python3 -B $V/vtbetter.py $a $O/h_$a.txt $O/n_$a.txt <(printf 'address\thead_table\temitter\temitter_table\n'; cat $K/VT_GONE.new) 2>&1); echo "== $a gate2 ${n:0:80} | $(echo "$r" | tail -1 | cut -c1-140)"; echo "$r" | grep STOP | grep -v GONE | cut -c1-230; done
