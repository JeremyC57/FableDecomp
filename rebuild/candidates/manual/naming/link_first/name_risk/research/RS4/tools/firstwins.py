"""firstwins.py <order file>: plays 'the first definition counts' on the uncut objects for every name that has a landed row: whose code does the linker take?"""
import pickle,sys,os,re,collections as C
H=os.environ['S']+'/research/RS4/'
D,home,_,_=pickle.load(open(H+'work/all.pkl','rb')); L={(d['n'],d['ob']):d for d in pickle.load(open(H+'work/final.pkl','rb'))}
for f in sys.argv[1:]:
    objs=[re.search(r'([0-9a-z_]+)(?:\.obj)?\s*$',l)[1] for l in open(f) if l.strip()]; pos={o:i for i,o in enumerate(objs)}
    c=C.Counter(); u=C.Counter()
    for n,o in D.items():
        if home[n] not in pos: c['home not linked']+=1; continue
        t=min((x for x in o if x in pos),key=pos.get)
        k="the row's object" if t==home[n] else 'an equal copy' if (n,t) not in L else 'a differing copy, '+('double definition' if 1 in(L[(n,t)]['sel'],L[(n,t)]['hsel']) else L[(n,t)]['beh'])
        c[k]+=1; u[k]+=(n,t) in L and L[(n,t)]['used']
    print(f,dict(c),'| of these names used by landed code:',{k:v for k,v in u.items() if v})
