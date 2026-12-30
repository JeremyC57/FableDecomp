# readers (transitive includers among row sources) of the headers each kit changes; read only, wt_census
import os,re,collections,json,csv
S='SCRATCH'; W=S+'/wt_census/rebuild'; O=S+'/cr/tmp1/ord'
inc=re.compile(rb'^[ \t]*#[ \t]*include[ \t]*["<]([^">]+)[">]',re.M)
hd={}
for r,d,f in os.walk(W+'/include'):
    for x in f:
        p=os.path.join(r,x); hd[os.path.relpath(p,W+'/include')]=p
base=collections.defaultdict(list)
for k in hd: base[os.path.basename(k)].append(k)
def res(n,rel=None):
    n=n.decode('latin1').replace('\\','/')
    if rel:
        q=os.path.normpath(os.path.join(os.path.dirname(rel),n))
        if q in hd: return q
    return n if n in hd else None
up=collections.defaultdict(set)
for k,p in hd.items():
    for m in inc.findall(open(p,'rb').read()):
        t=res(m,k)
        if t: up[t].add(k)
src=collections.defaultdict(set); nsrc=0
for r,d,f in os.walk(W+'/src/compiled'):
    for x in f:
        if x.endswith('.cpp'):
            nsrc+=1; p=os.path.join(r,x)
            for m in inc.findall(open(p,'rb').read()):
                t=res(m)
                if t: src[t].add(p)
def readers(hs):
    seen=set(hs); st=list(hs)
    while st:
        h=st.pop()
        for u in up[h]:
            if u not in seen: seen.add(u); st.append(u)
    s=set()
    for h in seen: s|=src[h]
    return len(s)
kh=collections.defaultdict(set)
for r in csv.reader(open(O+'/KIT_FILES.tsv'),delimiter='\t'):
    if len(r)>1:
        for c in r[1:2]:
            if '/include/' in c and c.startswith('rebuild/include/'): kh[r[0]].add(c[len('rebuild/include/'):])
out={k:readers([h for h in v if h in hd]) for k,v in kh.items()}
json.dump(out,open(S+'/swarm/plan_hdr.json','w'),indent=1)
print(nsrc,len(hd)); print(out)
