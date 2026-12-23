# mkkit.py KDIR: KIT.tsv from HAND.tsv and HANDOWN.in (one line per target address and new spelling)
import sys,collections
K=sys.argv[1]; T=collections.OrderedDict()
def add(t,new,o,self_): T.setdefault((t,new),[set(),False]); T[(t,new)][0].add(o); T[(t,new)][1]|=self_
for l in open(K+'/HAND.tsv').read().splitlines()[1:]:
    o,old,new,t=l.split('\t')
    if len(t)==8: add(t,new,o,t==o)
for l in open(K+'/HANDOWN.in').read().splitlines():
    q=l.split('\t')
    if q[1]!=q[2]: add(q[0],q[2],q[0],True)
    if len(q)>5 and len(q[5])==8: add(q[5],q[4],q[0],False)
with open(K+'/KIT.tsv','w') as f:
    f.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
    for (t,n),(o,s) in sorted(T.items()): f.write('\t'.join([t,'GEN','self' if s else 'callee','new','hand',n,','.join(sorted(o)),''])+'\n')
print(len(T),'lines')
