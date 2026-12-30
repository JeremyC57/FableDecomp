"""runrows.py: rows and headers the running kits change, from their folders (texts, KIT.tsv) -> running.pkl {row or header: kits}"""
from base import *
D=pickle.load(open(HERE+'dec.pkl','rb')); nn=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
o=collections.defaultdict(set); c={}
for k in RUN:
    n=set()
    for d in('swarm/kitwork/','swarm/from_b2/','research/draftread/','lanes/CB1/k/','lanes/CB2/k/','lanes/CB1/','lanes/CB2/'):
        p=S+'/'+d+k
        if not os.path.isdir(p): continue
        for r,ds,fs in os.walk(p):
            for f in fs:
                m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
                if m: n.add(m[1])
                q=os.path.join(r,f)
                i=q.find('/include/')
                if i>0 and f.endswith('.h'): n.add(q[i+1:])
                if f=='KIT.tsv' and k!='C_NR402_3':
                    for l in open(q,errors='replace'):
                        for x in re.findall(r'\b(0[01][0-9a-f]{6})\b',l.split('\t')[0]+'\t'+l): n.add(x); break
    CL=set()
    for l in open(W+'rebuild/candidates/manual/COORDINATION_CLAIMS.tsv',errors='replace'):
        f=l.rstrip('\n').split('\t')
        if len(f)>5 and re.search(r'\b%s\b'%k,f[5]) and f[4]=='claimed':
            for x in f[2].split(','): n.add(x.replace('rebuild/','')); CL.add(x.replace('rebuild/',''))
    if k=='C_NR402_3': n=set(CL)
    for x in KS.get(k,[]):
        if x in D and x in OPEN:
            w=nn(D[x]['right'])
            for s,v in BYT[x].items():
                if nn(s)!=w: n|=v
            if x in ent: n.add(x)
        elif x in ent: n.add(x)
    c[k]=len(n)
    for x in n: o[x].add(k)
pickle.dump(dict(o),open(HERE+'running.pkl','wb')); print(c)
perA,_=pickle.load(open(HERE+'an3.pkl','rb')); my=set().union(*[a|b for a,b in perA.values()]); print(len(o),'mine too',len(my&set(o)))
