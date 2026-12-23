"""nohome.py HEADDIR NEWDIR ROW... [name=address] : names the new objects refer to (undefined) that no landed row defines and no binding names; '+' = HEAD's object did not refer to it"""
import sys,os,re,collections
sys.path.insert(0,os.environ['KEEP']);import prove2 as P
N=P.N;A=[a for a in sys.argv[3:] if '=' not in a];S_=P.selfs([]);S_.update((a[a.rindex('=')+1:],a[:a.rindex('=')]) for a in sys.argv[3:] if '=' in a);H={N(v) for v in S_.values()}
B={}
for l in open('rebuild/oracles/reloc_bindings.tsv',encoding='utf-8',errors='replace'):
    q=l.rstrip('\n').split('\t'); B.setdefault(N(q[0]),set()).add(q[1])
r=collections.defaultdict(list)
for a in A:
    U=[{N(z['name']) for z in P.DC.read(d+'/'+a+'.obj')[1].values() if z['sec']==0 and z['cls']==2} for d in sys.argv[1:3]]
    for x in U[1]-H: r[x].append(('' if x in U[0] else '+')+a)
for x,l in sorted(r.items()): print(x[:110],sorted(B.get(x,[])),' '.join(l))
