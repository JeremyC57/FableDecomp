# nohome.py KIT [write]: function copies of a built kit that are new or changed in bytes and whose name no table binds (gate step 5, "no-home"): the landed row with that very leaf gives the addr: line of NOHOME_BOOK.tsv
import sys,os,collections; sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC, census_pairs as CP
from objeq_rename import N
K=sys.argv[1]; O=os.environ['L']+'/b/'+K; os.chdir(os.environ['W']); ent=CP.catalog('.'); P,_=CP.pairs('.',os.environ['CENSUS_CACHE'],ent=ent)
home=collections.defaultdict(list)
for k,v in P.items():
    if k.endswith('#self') and v: home[N(v)].append(k[:8])
bound=set()
for f in ('rebuild/oracles/reloc_bindings.tsv','rebuild/oracles/nohome_copies.tsv'):
    for l in open(f,encoding='utf-8',errors='replace'):
        for t in l.rstrip('\n').split('\t')[:2]:
            if t[:1] in '?_': bound.add(N(t))
def sect(p):
    s,y=DC.read(p); d={}
    for k,i in DC._key(s).items():
        x=s[i]
        if k[1].startswith('.text'): d[k]=(x['size'],x['raw'],[(o,t,N(y[j]['name'])) for o,j,t in x['rel'] if not y[j]['name'].startswith('$')])
    return d
lead=lambda k:k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else str(k[2]))
out={}
for l in open(O+'/OWNERS.tsv').read().splitlines()[1:]:
    a,leaf=l.split('\t')[:2]; H,Q=(sect(f'{O}/_work/obj/{a}.{w}.obj') for w in('head','new'))
    for k in Q:
        s=lead(k)
        if s==N(leaf) or H.get(k)==Q[k]: continue
        only_names=k in H and H[k][:2]==Q[k][:2]
        b='bound' if N(s) in bound else 'UNBOUND'; h=','.join(home.get(N(s),[])) or '-'
        if b=='UNBOUND': print(a,'new' if k not in H else 'names' if only_names else 'BYTES',Q[k][0],s,'home',h); out.setdefault(s,(h,[]))[1].append(a)
if 'write' in sys.argv:
    L=[(s,h,r) for s,(h,r) in sorted(out.items()) if len(h)==8 and s.startswith('??_G') and s not in ()]
    print(len(L),'candidates')
    for s,h,r in L: print(s,'addr:'+h,r)
