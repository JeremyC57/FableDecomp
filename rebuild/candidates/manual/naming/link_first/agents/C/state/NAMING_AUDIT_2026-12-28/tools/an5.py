import pickle,os,re,collections,glob,random
S=os.environ['S'];W=S+'/wt_coord';RW=pickle.load(open(S+'/tmp1/na/RW.pkl','rb'));txt=pickle.load(open(S+'/tmp1/na/txt.pkl','rb'))
st={}
for l in open(W+'/rebuild/candidates/manual/COORDINATION_CLAIMS.tsv',errors='replace'):
    x=l.rstrip('\n').split('\t')
    if len(x)<5: continue
    for a in re.findall(r'\b[0-9a-f]{8}\b',x[2].lower()): st[(x[1],a)]=x[4].strip().lower()
op=collections.defaultdict(set)
for (w,a),v in st.items():
    if v=='claimed': op[w].add(a)
allr=set().union(*[set(v) for v in RW.values()]);core=set().union(*[set(v) for k,v in RW.items() if k[0] in '1234567' and k[:2] not in('10','11')])
print('open claims',{w:len(v) for w,v in op.items()},'cover of',len(core),'core rows:',{w:len(v&core) for w,v in op.items()},'any',len(core&set().union(*op.values())))
# members
strip=lambda t:re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"','',t,flags=re.S)
CL=re.compile(r'\b(?:class|struct)\s+([A-Za-z_]\w*)\s*(?::[^{;()]*)?\{')
def bodies(c):
    for m in CL.finditer(c):
        i=m.end();d=1
        while i<len(c) and d: d+=(c[i]=='{')-(c[i]=='}');i+=1
        yield m.group(1),c[m.end():i-1]
def flat(b):
    o='';d=0
    for ch in b:
        if ch=='{': d+=1
        elif ch=='}':
            d-=1
            if d==0:o+=';'
        elif d==0:o+=ch
    return o
def fields(b):
    r=set()
    for s in re.split(r';|\b(?:public|private|protected)\s*:',flat(b)):
        s=s.strip()
        if '(' in s or not s or s.startswith(('typedef','enum','friend','static','class','struct','union','template','#')) and not re.match(r'(struct|class|union)\s+\w+\s*\*?\s*\w+(\[|$)',s): continue
        m=re.search(r'([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?::\s*\d+)?$',s)
        if m and ' ' in s: r.add(m.group(1))
    return r
hdr={}
inc=re.compile(r'^[ \t]*#[^\n]*(?:\\\n[^\n]*)*',re.M)
for p in glob.glob(W+'/rebuild/include/engine/*.h'):
    n=os.path.basename(p)[:-2]
    for k,b in bodies(inc.sub('',strip(open(p,errors='replace').read()))):
        if k==n: hdr.setdefault(n,set()).update(fields(b))
PAD=re.compile(r'pad|gap|fill|unk|reserved|opaque|storage|bytes|raw|^_|^f?_?[0-9a-fA-F]+$|^(field|m|f|o|d|off|at)_?(0x)?[0-9a-fA-F]+$',re.I)
rows=dr=0;R1=set();R2=set();R3=set();ex=collections.Counter()
for a,t in txt.items():
    for k,b in bodies(inc.sub('',strip(t))):
        if not hdr.get(k): continue
        f=fields(b)
        if not f: continue
        R1.add(a);named={x for x in f if not PAD.search(x)};o=named-hdr[k]
        if o: R2.add(a);[ex.update([k+'::'+x]) for x in o]
        if any(PAD.search(x) for x in f): R3.add(a)
print('headers with fields',sum(1 for v in hdr.values() if v),'| rows with own data members of a class that has a header',len(R1),'| rows with a real-looking member name the header does not have',len(R2),'distinct',len(ex),'| rows with filler members there',len(R3));print(ex.most_common(25))
pickle.dump((R1,R2),open(S+'/tmp1/na/mem.pkl','wb'))
