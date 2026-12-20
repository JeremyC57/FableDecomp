import os,collections,sys,pickle
C=sys.argv[1]; best={}
for f in os.listdir(C):
    if not f.endswith('.tsv'): continue
    a=f.split('.')[0]; m=os.path.getmtime(os.path.join(C,f))
    if a not in best or m>best[a][0]: best[a]=(m,f)
D=collections.defaultdict(set); U=collections.defaultdict(set)
for a,(m,f) in best.items():
    for l in open(os.path.join(C,f),errors='replace'):
        p=l.rstrip('\n').split('\t',1)
        if len(p)<2: continue
        if p[0]=='D' and not p[1].startswith('.') and not p[1].startswith('$'): D[p[1]].add(a)
        elif p[0]=='U': U[p[1]].add(a)
pickle.dump((dict(D),dict(U)),open('defidx.pkl','wb'))
print(len(best),len(D),len(U))
