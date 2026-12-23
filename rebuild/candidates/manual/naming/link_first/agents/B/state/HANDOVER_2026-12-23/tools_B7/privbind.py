# privbind.py KDIR : landed rows outside the kit that bind a kit row's address under another name than its new self
import sys
B='LANEROOT/p9_b7/'; K=B+sys.argv[1]+'/'; H=[l.split('\t') for l in open(K+'HAND.tsv').read().split('\n')[1:] if l]; N={h[0]:h[2] for h in H if h[0]==h[3]}; own=set(open(K+'A.txt').read().split()); R={}
for l in open(B+'hw/rebuild/oracles/reloc_bindings.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1 and q[1] in N and q[0]!=N[q[1]] and (len(q)<3 or q[2] not in own): R.setdefault(q[1],[]).append((q[2] if len(q)>2 else '-',q[0][:90]))
for a in sorted(R): print(a,len(R[a]),*('%s:%s'%x for x in R[a][:12]))
