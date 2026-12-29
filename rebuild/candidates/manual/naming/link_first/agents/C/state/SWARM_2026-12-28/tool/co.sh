#!/bin/bash
# co.sh KIT : lane 2 kit in lanes/CB2/r/KIT -> NAME_ONLY / COPIES_ONLY / TEST_NEEDED per row (B2's copiesonly.py, read and accepted by main 22:10). Needs cc/head and cc/new from copychk.sh and the final texts in e/.
S=/tmp/claude-0/s/912842151751/scratchpad; K=$S/lanes/CB2/r/$1; C=$S/lanes/CB2/extra/$1/CATALOG_EDITS.tsv; O=$K/copiesonly; mkdir -p $O
[ -f "$C" ] || { [ -f $K/CATALOG_EDITS.tsv ] && C=$K/CATALOG_EDITS.tsv || { C=$O/cat0.tsv; printf 'address\tfield\told\tnew\n' > $C; }; }
python3 - $1 $K $O/HAND.tsv <<'P'
import sys,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; kit,K,out=sys.argv[1:]
rows=[l.split()[0] for l in open(K+'/in.txt') if l.strip()]
N={(q[2],q[3]) for q in (l.rstrip('\n').split('\t') for l in open(S+'swarm/order/SUPPLIER.tsv')) if len(q)>3 and re.fullmatch('[0-9a-f]{8}',q[2])}
open(out,'w').write('owner\told\tnew\ttarget\n'+''.join('%s\t-\t%s\t%s\n'%(r,n,a) for r in rows for a,n in sorted(N) if n!='-'))
P
[ -f $K/tests.tsv ] && X=$K/tests.tsv || X=-
python3 $S/swarm/tool/copiesonly.py $K/in.txt $S/wt_coord $K/e $K/cc/head $K/cc/new $C $X --hand $O/HAND.tsv "${@:2}" > $O/result.tsv 2> $O/err.txt; tail -1 $O/err.txt; echo "result: $O/result.tsv"
