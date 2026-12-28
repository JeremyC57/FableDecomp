exec(open('/tmp/claude-0/s/912842151751/scratchpad/tmp1/na/an.py').read().split('import random;')[0].replace('print(','(lambda *a,**k:None)('))
import builtins,random,glob;pr=builtins.print;random.seed(5)
txt=pickle.load(open(S+'/tmp1/na/txt.pkl','rb'))
strip=lambda t:re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"','',t,flags=re.S)
hd={os.path.basename(p)[:-2]:p for p in glob.glob(W+'/rebuild/include/engine/*.h')}
thin=0;adr=set();adrn=collections.Counter();loc=set();locH=set();fwd=0;lc=collections.Counter();mem=set()
CL=re.compile(r'\b(?:class|struct|union)\s+(?:__declspec\([^)]*\)\s*)?([A-Za-z_]\w*)\s*(?::[^{;]*)?\{')
ADR=re.compile(r'\b\w*_(?:0x)?[0-9a-fA-F]{8}\w*\b')
for a,t in txt.items():
    c=strip(t)
    if not re.sub(r'#[^\n]*','',c).strip(): thin+=1;continue
    c2=re.sub(r'#[^\n]*','',c)
    ad={x for x in ADR.findall(c2)}
    if ad: adr.add(a)
    for x in ad: adrn[x]+=1
    d={x for x in CL.findall(c)}
    if d: loc.add(a);lc.update(d)
    if d&set(hd): locH.add(a)
    if re.search(r'\b(?:unk|unknown|field|pad|m_unk|m_field|_pad|m_pad|gap|filler)_?(?:0x)?[0-9a-fA-F]*\b\s*[;\[]',c2,re.I): mem.add(a)
code=len(txt)-thin
pr('rows with code of their own',code,'thin',thin)
pr('rows with an address in a code name',len(adr),'distinct such names',len(adrn))
pr('rows that define a class/struct of their own',len(loc),'of these: a class that has a shared engine header',len(locH),'distinct local class names',len(lc))
pr(' most used local names',lc.most_common(25))
pr(' local names redefined over header classes',collections.Counter({k:v for k,v in lc.items() if k in hd}).most_common(15))
pr('rows with filler/unknown members in own classes',len(mem))
# headers
H=glob.glob(W+'/rebuild/include/**/*.h',recursive=True)+glob.glob(W+'/rebuild/include/**/*.hpp',recursive=True)
hs=collections.Counter();nm=collections.Counter();bad_h=collections.Counter();members=0
for p in H:
    if '_quarantine' in p: continue
    c=re.sub(r'#[^\n]*','',strip(open(p,errors='replace').read()));k='engine' if '/engine/' in p else 'other';hs[k]+=1
    un=re.findall(r'\b(?:unk|unknown|field|m_unk|m_field)_?(?:0x)?[0-9a-fA-F]+\b\s*[;\[]',c,re.I); pd=re.findall(r'\b\w*(?:pad|gap|filler)\w*\s*\[',c,re.I)
    if un: bad_h[k+' unknown members (files)']+=1;nm[k+' unknown members']+=len(un)
    if pd: bad_h[k+' filler (files)']+=1;nm[k+' filler members']+=len(pd)
    ad=set(ADR.findall(c))
    if ad: bad_h[k+' address names (files)']+=1;nm[k+' address names']+=len(ad)
    sd=[x for x in CL.findall(c) if re.search(r'Unproven|_Retail$|Methods$|View$|Shape$|_Calls$|Local$|Layout$',x)]
    if sd: bad_h[k+' stand-in classes (files)']+=1;nm[k+' stand-in classes']+=len(sd)
pr('headers',dict(hs),dict(bad_h),dict(nm))
# desc quality
D=[(a,s,DE[(a,s)]) for a,s in self_.items() if ev(s,a)=='desc']
pr('desc basis',collections.Counter(b.split(':')[0] for a,s,b in D).most_common(12));[pr('  ',a,s[:110],b[:60]) for a,s,b in random.sample(D,14)]
v=[x for x in D if re.search(r'Unknown|Helper|Sub\d|Func\d|Thing\d|Object\d|Impl\d|Stub|Virtual|View@|Slot\d|Local',x[1])];pr('desc that still read like stand-ins',len(v));[pr('  ',a,s[:100]) for a,s,b in random.sample(v,min(8,len(v)))]
# desc with same head in PDB
ph=collections.defaultdict(set)
for s in pdb: ph[head(s)].add(s)
pr('desc whose Class::name stands in a PDB with other types',sum(1 for a,s,b in D if s.startswith('?') and head(s) in ph))
# classes that no PDB knows, over self names
cls=set()
for s in pdb: cls|=set(re.findall(r'(?:@|[UV])([A-Za-z_]\w+)(?=@)',s))
nk=collections.Counter(NS.klass(s) for a,s in self_.items() if ev(s,a) in('unproven','desc','standin') and NS.klass(s) and NS.klass(s) not in cls);pr('self names in a class no PDB name knows',sum(nk.values()),len(nk),nk.most_common(20))
