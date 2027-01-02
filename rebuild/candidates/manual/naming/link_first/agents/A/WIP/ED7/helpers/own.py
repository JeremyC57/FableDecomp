"""own.py : does the object of a row define the name the tables give the row. Name = self_symbols.tsv, else the first `// Leaf:` line that is a mangled name. Rows: files committed after their newest symbol cache entry, rows without an entry, and the units of thin rows
that are one of these; compiled from the worktree. The other rows and thin rows are read from the cache. Run: own.py > own.log; resumes from own.pkl. -> own.tsv: row, name, unit, what the object defines"""
import os,re,sys,pickle,subprocess
W=os.environ['W'].rstrip('/')+'/'; O=os.environ['L']+'/helpers/'; D,cat,S1=pickle.load(open(O+'d.pkl','rb')); h=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
sys.path.insert(0,W+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
t=open(W+'rebuild/build_candidates.ps1',errors='replace').read(); fl={}
for m in re.finditer(r"Address = '([0-9a-f]{8})'(.*?)\n    }",t,re.S):
    f=re.search(r"CompilerFlags = '([^']+)'",m[2]); fl[m[1]]=[x for x in (f[1].split() if f else []) if x not in('/O2','/Oy','/W3')]
bys={s:a for a,s in cat.items()}; unit={}; name={}; anon=0
for a,s in cat.items():
    p=W+'rebuild/src/compiled/'+s
    if not s or not os.path.exists(p): continue
    x=open(p,errors='replace').read(); y=re.sub(r'//[^\n]*','',x); i=re.search(r'#\s*include\s*"\.\./src/compiled/([^"]+)"',y)
    unit[a]=i[1] if i and not re.search(r'[{;]',re.sub(r'#[^\n]*','',y)) else s
    l=[q for q in re.findall(r'// Leaf:\s*(\S+)',x) if re.match(r'[?@_]\S*',q)]; name[a]=S1.get(a) or (l[0] if l else None)
for _ in range(6):   # a unit that is itself a thin row: go on to the file with the text
    for a,s in list(unit.items()):
        b=bys.get(s)
        if b and unit.get(b,s)!=s: unit[a]=unit[b]
new=set(open(O+'newer.lst').read().split()); us=set(unit.values()); rep={}   # unit file -> a row with its flags
for a,s in unit.items():
    if cat[a]==s: rep[s]=a
todo=sorted(s for s in us if s in rep and (rep[s] in new or rep[s] not in D)); print('rows',len(unit),'| with a name',sum(v is not None for v in name.values()),'| units',len(us),'| to compile',len(todo),flush=True)
P=O+'own.pkl'; N=pickle.load(open(P,'rb')) if os.path.exists(P) else {}; env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]); o=O+'o/own.obj'
for k,s in enumerate(todo):
    if s in N: continue
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',W+'rebuild/src/compiled/'+s,o]+fl[rep[s]],env=env,capture_output=True,text=True)
    N[s]={x['name'] for x in coff(o)[1].values() if x['sec']>0} if os.path.exists(o) else None
    if k%200==0: pickle.dump(N,open(P,'wb')); print(k,flush=True)
pickle.dump(N,open(P,'wb')); out=[]; un=0; nc=[s for s,v in N.items() if v is None]
for a,s in sorted(unit.items()):
    n=name[a]
    if not n: continue
    d=N.get(s) or D.get(rep.get(s))
    if d is None: un+=1; continue
    if n in d: continue
    if h(n) in {h(x) for x in d}: anon+=1; continue
    out.append((a,n,'table' if a in S1 else 'Leaf','thin' if cat[a]!=s else 'own',s,' '.join(sorted(x for x in d if x[0] in '?_@' and not x.startswith(('??_C','__real','??_7','??_R'))))[:400]))
open(O+'own.tsv','w').write(''.join('\t'.join(q)+'\n' for q in out)); print('not compiled',len(nc),nc[:10],'| not read',un,'| only the namespace number',anon,'| name not in the object',len(out)); print('DONE')
