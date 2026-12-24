"""kitline.py FOLDER [fix] : HAND targets without a binder line in the KIT table; fix adds them (route hand_port)"""
import os,sys,glob,collections
d=os.environ['KEEP']+'/'+sys.argv[1]+'/'; k=glob.glob(d+'E1_*.tsv')[0]; L=open(k).read().splitlines(); kit=collections.defaultdict(set); A=collections.OrderedDict()
for l in L[1:]:
    q=l.split('\t'); kit[q[0]].add(q[5])
for l in open(d+'HAND.tsv').read().splitlines()[1:]:
    q=l.split('\t')
    if len(q)>3 and q[2] not in kit[q[3]]: A.setdefault((q[3],q[2]),[]).append(q[0])
for (t,n),o in A.items(): print(t,n[:110],' '.join(o))
if sys.argv[2:]==['fix']: open(k,'w').write('\n'.join(L+['\t'.join((t,'ED1','binder','binder','hand_port',n,' '.join(sorted(set(o))),'')) for (t,n),o in A.items()])+'\n')
print(len(A),'targets without a line')
