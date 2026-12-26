"""symidx.py : index of the object symbol lists ($L/orphan_cache_own, $S/orphan_cache): newest list per row -> $L/symidx.pkl {symbol: 'U rows / D rows'} for all undefined symbols"""
import os,pickle,collections
new={}
for d in (os.environ['L']+'/orphan_cache_own',os.environ['S']+'/orphan_cache'):
    for e in os.scandir(d):
        if not e.name.endswith('.tsv'): continue
        a=e.name[:8]; m=e.stat().st_mtime
        if a not in new or m>new[a][0]: new[a]=(m,e.path)
I=collections.defaultdict(list); D=collections.defaultdict(list)
for a,(m,p) in new.items():
    for l in open(p,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)<2: continue
        if q[0]=='U': I[q[1]].append(a)
        elif not q[1].startswith('.'): D[q[1]].append(a)
pickle.dump((dict(I),dict(D),len(new)),open(os.environ['L']+'/symidx.pkl','wb')); print(len(new),'rows',len(I),'symbols')
