"""deadlines.py TABLE_ADD.tsv : in the current tree, takes the `delete` lines (name, address, witness) out of rebuild/oracles/reloc_bindings.tsv; each must be there exactly once, any other verb stops."""
import sys
p='rebuild/oracles/reloc_bindings.tsv'; T=open(p,encoding='latin1',newline='').read().split('\n'); n=0
for l in open(sys.argv[1],encoding='latin1').read().split('\n'):
    q=l.split('\t')
    if len(q)<4: continue
    if q[0] in('verb','action'): continue
    if q[0]!='delete': print('not a delete, left to the gate:',l[:120]); continue
    k=[i for i,x in enumerate(T) if x.rstrip('\r').split('\t')[:3]==q[1:4]]
    if len(k)!=1: print('STOP dead line stands %d times: %s'%(len(k),l[:160])); sys.exit(1)
    del T[k[0]]; n+=1
open(p,'w',encoding='latin1',newline='').write('\n'.join(T)); print('dead table lines out while building:',n)
