import sys,os;sys.path.insert(0,'tools')
import cause,ident,collections,hashlib,re
L=[l.rstrip('\n').split('\t') for l in open('tmp/cause.tsv')][1:]
FT={(x[0],x[2]):x[3] for x in (l.rstrip('\n').split('\t') for l in open('tmp/flagtest.tsv'))}
RF={(x[0],x[2]):x[4] for x in (l.rstrip('\n').split('\t') for l in open('tmp/refs.tsv'))}
G=collections.defaultdict(list)
for r in L:
    k,n,h,a,v,nh,nc,ho,co,hl,cl,hf,cf=r
    if v!='BYTES' or FT.get((n,a),'').startswith('FLAGS'): continue
    c,m,_=ident.ident(cause.T and [l.split('\t')[1] for l in [n+'\t'+U[n]]][0]) if False else cause.T[n]
    key=((c[-1] if c else '')+'::'+m, re.sub(r':\d+$','',cl), k.split('/')[0], ho+'>'+co)
    G[key].append(r)
print(sum(map(len,G.values())),len(G))
for k,v in sorted(G.items(),key=lambda t:-len(t[1]))[:int(sys.argv[1]) if len(sys.argv)>1 else 90]:
    print(len(v),len({r[1] for r in v}),*k,'| home',collections.Counter(re.sub(r':\d+$','',r[9]) for r in v).most_common(2),'| ref',dict(collections.Counter(RF.get((r[1],r[3])) for r in v)),'| sizes',collections.Counter((r[5],r[6]) for r in v).most_common(3))
