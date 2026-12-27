# homename.py FOLDER: targets of FOLDER/handrun.out outside its list: the home's name at HEAD, the names other kits of mine give, against the name bound
import os,sys,re,glob,collections
L=os.environ['L']; D=sys.argv[1]; H=glob.glob(L+'/v12/kt/head_*')[0]+'/rebuild'; K=set(open(D+'/all.lst').read().split())
SS=collections.defaultdict(set)
for l in open(H+'/oracles/self_symbols.tsv'): q=l.split('\t'); SS[q[0]].add(q[1])
G=collections.defaultdict(dict)
for f in glob.glob(L+'/k/*/HAND.tsv'):
    for l in open(f):
        q=l.rstrip('\n').split('\t')
        if len(q)>3 and q[0]==q[3]: G[q[0]][q[2]]=f.split('/')[-2]
B=collections.defaultdict(set)
for l in open(D+'/handrun.out'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[3] not in K and re.match(r'[0-9a-f]{8}$',q[3]): B[(q[3],q[2])].add(q[0])
for (h,n),r in sorted(B.items()):
    f=glob.glob(H+'/src/compiled/*/*/*_%s.cpp'%h); lf=set()
    if f:
        m=re.search(r'^// Leaf: *(\S+)',open(f[0],encoding='latin-1').read(),re.M)
        if m: lf={m[1]}
    ok='HEAD' if n in SS[h]|lf else ('KIT '+G[h][n] if n in G[h] else 'OPEN')
    if h>='01230000': ok='DATA'
    print(ok,h,n,'| rows',' '.join(sorted(r)),'' if ok!='OPEN' else '| at HEAD %s %s'%(sorted(SS[h]|lf) or ('no name' if f else 'NO ROW'),dict(G[h])))
