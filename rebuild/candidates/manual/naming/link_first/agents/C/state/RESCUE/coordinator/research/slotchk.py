import re,struct,sys,io,contextlib,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad'; KIT=sys.argv[1]
exec(open(S+'/research/dis.py').read().split('for x in sys.argv')[0])
s=open(S+'/research/nestnames.py').read().replace("if not h['fablewin']: miss","L.append((sym,h['egor'],f[-12:-4],path,t.group(5)))\n                if not h['fablewin']: miss").replace("n=0; hit","L=[]; n=0; hit")
sys.argv=['x',KIT]
with contextlib.redirect_stdout(io.StringIO()): exec(s)
F={}
for p in glob.glob('rebuild/src/compiled/00/[cdef]*/*.cpp'): F[p[-12:-4]]=p
V={}
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    m=re.match(r'\?\?_7(\S+?)@@6B@\t([0-9a-f]{8})\t',l)
    if m: V.setdefault(m.group(1),set()).add(int(m.group(2),16))
ok=0;no=[];src={}
for sym,e,r,path,fn in L:
    g=False; seen=[]
    for v in V.get(path,()):
        for a in struct.unpack('<9I',rd(v,36)):
            a='%08x'%a
            if a not in F: continue
            t=src.setdefault(a,open(F[a],errors='replace').read())
            if sym in t or re.search(re.escape(path.split('@')[0])+r'::'+fn+r'\(',t): g=True
            seen.append(os.path.basename(F[a])[:60])
    if g: ok+=1
    else: no.append((r,sym[:90],seen[:7]))
print('declared',len(L),'in the class table at its landed home',ok,'not found',len(no)); print(*no[:12],sep='\n')
