"""emit.py KIT.tsv [ROOT] : which landed objects (orphan cache, newest entry of each row) define a new name of the kit, for every address of the kit. Out: address, defining rows"""
import os,sys,collections,re
D=os.environ['S']+'/orphan_cache/'; N={}
for l in open(sys.argv[1]).read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>5: N[q[5]]=q[0]
new={}
with os.scandir(D) as it:
    for e in it:
        if e.name.endswith('.tsv'):
            a=e.name[:8]; m=e.stat().st_mtime
            if a not in new or m>new[a][0]: new[a]=(m,e.path)
H=collections.defaultdict(list); U=collections.defaultdict(list)
for a,(m,p) in new.items():
    t=open(p,errors='replace').read()
    if '?clear@' not in t and '--all' not in sys.argv: continue
    for l in t.split('\n'):
        q=l.split('\t')
        if len(q)>1 and q[1] in N: (H if q[0]=='D' else U)[q[1]].append(a)
        elif len(q)>1 and q[0] in N: (H if 'D' in q[1:] else U)[q[0]].append(a)
for s,a in sorted(N.items(),key=lambda x:x[1]): print(a,re.match(r'\?(\w+)@\?\$(\w+)',s).groups(),'defined in',sorted(H[s]),'used in',sorted(U[s]))
