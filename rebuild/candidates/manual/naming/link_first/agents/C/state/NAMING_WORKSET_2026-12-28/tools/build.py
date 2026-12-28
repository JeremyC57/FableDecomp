exec(open('/tmp/claude-0/s/912842151751/scratchpad/tmp1/na/an.py').read().split('import random;')[0].replace('print(','(lambda *a,**k:None)('))
import builtins,subprocess,json;pr=builtins.print
WS=S+'/tmp1/ws';C=W+'/rebuild/src/compiled/';I=W+'/rebuild/include/'
# ---- text, includes, locations
TX={}
def rd(p):
    if p not in TX:
        try: TX[p]=open(p,errors='replace').read().split('\n')
        except OSError: TX[p]=None
    return TX[p]
INC=re.compile(r'^[ \t]*#[ \t]*include[ \t]+["<]([^">]+)[">]')
G={}
def incs(p):
    if p not in G:
        o=[]
        for l in rd(p) or []:
            m=INC.match(l)
            if m:
                x=m.group(1)
                for q in ([W+'/rebuild/src/compiled/'+x.split('src/compiled/')[1]] if 'src/compiled/' in x else [I+x,os.path.join(os.path.dirname(p),x),I+'engine/'+x]):
                    if os.path.isfile(q): o.append(os.path.normpath(q));break
        G[p]=o
    return G[p]
CL={}
def files(p):
    if p not in CL:
        s=[p];k={p}
        for x in s:
            for y in incs(x):
                if y not in k:k.add(y);s.append(y)
        CL[p]=s
    return CL[p]
def token(s):
    if s.startswith('??_7') or s.startswith('??_G'): return NS.klass(s),'class'
    if s.startswith('??0'): return NS.klass(s),'ctor'
    if s.startswith('??1'): return '~'+NS.klass(s),'dtor'
    if s.startswith('??$?0') : return NS.klass(s) ,'ctor'
    if s.startswith('??') and not s.startswith('??$'): return NS.klass(s),'operator'
    m=meth(s)
    if not s.startswith('?'): m=re.sub(r'^[_@]','',s,count=1);m=re.sub(r'@\d+$','',m)
    return m,'name'
COM=re.compile(r'//.*$');cache={}
def locs(src,s,lim=4):
    k=(src,s)
    if k in cache: return cache[k]
    t,kind=token(s);out=[]
    if not t: cache[k]=[];return []
    r=re.compile((r'~\s*'+re.escape(t[1:]) if t[0]=='~' else r'(?<![\w~])'+re.escape(t))+(r'\s*\(' if kind in('ctor','dtor') else r'\b'))
    if kind in('class','operator'): r=re.compile(r'\b(?:class|struct)\s+'+re.escape(t)+r'\b(?!\s*;)')
    kl=NS.klass(s);cand=[]
    for i,f in enumerate(files(src)):
        L=rd(f)
        if not L or not any(t.lstrip('~') in l for l in L): continue
        for n,l in enumerate(L,1):
            c=COM.sub('',l)
            if r.search(c) and not c.lstrip().startswith('#'):
                sc=(0 if i==0 else 2)+(0 if ';' in c or '{' in c else 1); cand.append((sc,i,n,os.path.relpath(f,W),l.strip()[:150]))
    cand.sort(key=lambda x:x[:3]);out=[(f,n,x) for _,_,n,f,x in cand[:lim]];
    cache[k]=out;return out
# ---- claims
cl={}
for l in open(W+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv',errors='replace'):
    x=l.rstrip('\n').split('\t')
    if len(x)>4:
        for a in re.findall(r'\b[0-9a-f]{8}\b',x[2].lower()): cl[a]=(x[1],x[4].strip().lower(),(x[5] if len(x)>5 else '')[:60])
ACT=re.compile(r'C_(FILLINSERT_1|WEATHER_1|ONEFILE_2|ONEFILE_3|CPPFORM_1|MESHCHUNK_1|STRPARSER_1|PERSISTCTX_2|BANKFILE_1|HOMENAME_4|COMPDELETE_1|ACTIONDTOR_1|GETSUBDEF_[123]|WEAPONDATA_1|LASTTABLES_[12]|SHARED_3|SHARED_1C|EMPTYSCRIPT_1|R4NAMES_\d+)\b')
kit=collections.defaultdict(set)
for a,(w,st,n) in cl.items():
    if w=='C' and st=='claimed':
        m=ACT.search(n)
        if m: kit[a].add(m.group(0))
import glob
for d in glob.glob(S+'/lanes/CB2/r/C_*')+glob.glob(S+'/codex_review/kits/C_*'):
    k=os.path.basename(d)
    if ACT.fullmatch(k):
        for f in ('rows.txt','ROWS.txt','all.txt'):
            if os.path.isfile(d+'/'+f):
                for a in re.findall(r'\b[0-9a-f]{8}\b',open(d+'/'+f).read().lower()): kit[a].add(k)
pr('rows in prepared kits',len(kit),collections.Counter(k for v in kit.values() for k in v).most_common(20))
# ---- pdb candidates
ph=collections.defaultdict(list)
for s in pdb: ph[head(s)].append(s)
pm=collections.defaultdict(set)
for s in pdb:
    if s.startswith('?') and not s.startswith('??'): pm[meth(s)].add(s)
sets=NS.pdb_sets()
# ---- items
IT={}
def item(t): return IT.setdefault(t,dict(addr=t,why=set()))
for t in bad: item(t)['why'].add('calls')
for t in P:
    if t not in R and len(P[t])>1: item(t)['why'].add('data')
NT=collections.defaultdict(list)
for l in open(W+'/rebuild/candidates/manual/naming/link_first/agents/A/table_sweep_2026-12-28/NAMES.tsv').read().splitlines()[1:]:
    x=l.split('\t');t=x[2].lower().zfill(8)
    if self_.get(t) and self_[t]!=N(x[1]): item(t)['why'].add('table');NT[t].append((N(x[1]),x[4].split(',')))
UN={}
def src(a): return C+NS.owner_source(R[a]['cat']['Source'])
for t,it in IT.items():
    h=self_.get(t,'');it['home']=h;it['home_ev']=ev(h,t) if h else 'no row'
    it['home_src']=os.path.relpath(src(t),W) if t in R else ''
    it['kit']=sorted(kit.get(t,()));it['claim']=cl.get(t)
    U={}
    for s,c in P.get(t,{}).items():
        if s==h: it['right_users']=len(c);continue
        U[s]=dict(ev=ev(s,t),rows=sorted(c),table=False)
    for s,c in NT.get(t,[]):
        d=U.setdefault(s,dict(ev=ev(s,t),rows=[],table=True));d['rows']=sorted(set(d['rows'])|set(c));d['table']=True
    for s,d in U.items():
        by=collections.defaultdict(list)
        for a in d['rows']:
            if a not in R: continue
            by[tuple((f,n,x) for f,n,x in locs(src(a),s))].append((a,os.path.relpath(src(a),W)))
        d['loc']=[(list(k),v) for k,v in sorted(by.items(),key=lambda z:-len(z[1]))]
        d['kits']=sorted({k for a in d['rows'] for k in kit.get(a,())})
        d['others']=collections.Counter(cl[a][0]+' '+cl[a][2] for a in d['rows'] if a in cl and cl[a][1]=='claimed' and cl[a][0]!='C').most_common(3)
    it['used']=U
    hh=head(h) if h else None;c=set(ph.get(hh,[])) if hh else set()
    for s in U: c|=set(ph.get(head(s),[]))
    it['pdb']=sorted(c-{h})[:8]
pickle.dump(IT,open(WS+'/items.pkl','wb'))
nol=sum(1 for i in IT.values() for d in i['used'].values() for k,v in d['loc'] if not k)
pr('items',len(IT),collections.Counter(tuple(sorted(i['why'])) for i in IT.values()),'names',sum(len(i['used']) for i in IT.values()),'groups without a place',nol,'of',sum(len(d['loc']) for i in IT.values() for d in i['used'].values()))
pr('in prepared kits',sum(bool(i['kit']) or any(d['kits'] for d in i['used'].values()) for i in IT.values()))
key=collections.Counter(NS.klass(i['home']) or '-' for i in IT.values());pr(len(key),key.most_common(40))
