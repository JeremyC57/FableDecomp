# usage (repo root): python3 t3_restore.py <L>  -- reinserts the T3_PORT_QUEUE lines a landing set aside in <L>/aside.json ([[index, line], ...]) byte-identically (R47-2 / R58-2)
import json,sys
L=sys.argv[1]; p='rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv'
ls=open(p).read().split('\n'); a=json.load(open(L+'/aside.json'))
for i,x in sorted(a): ls.insert(i,x)
open(p,'w').write('\n'.join(ls)); print('restored',len(a))
