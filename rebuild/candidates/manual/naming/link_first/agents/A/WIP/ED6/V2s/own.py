import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
o=Ob(A[0]); inv=collections.defaultdict(list)
for a,l in LEAF.items():
    if a[:4]=='00c8' or a[:4]=='00c9' or a[:4]=='00ca': inv[l].append(a)
for n in sorted(o.fn,key=lambda n:sorted(T.get(n,['z']))[0]):
    H=sorted(T.get(n,())); print(' '.join(H) or 'no home',n,[compare(o,n,h)[:2] for h in H])
