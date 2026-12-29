"""sweep.py PART OF : every landed row whose object defines class tables (symbol cache) is compiled from the snapshot; every slot of every table with a known address
is compared with Fable.exe. Kinds: OTHER = the name in our slot belongs to another landed address; PURE = our slot is __purecall, Fable.exe has a function;
NOHOME = the name in our slot belongs to no landed row; STUB = we name a function, Fable.exe has __purecall. Output out_PART.tsv, one line per table and object."""
import os,sys,struct,subprocess,re,glob,collections,shutil
S=os.environ['S']; T=os.environ.get('TS',S+'/tabsweep'); W=T+'/snap'; part,of=int(sys.argv[1]),int(sys.argv[2])
d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
SEC=[struct.unpack_from('<IIII',d,o+40*k+8) for k in range(n)]
def rd(v):
    for vs,va,rs,rp in SEC:
        if va+0x400000<=v<va+0x400000+rs-3: return struct.unpack_from('<I',d,rp+v-va-0x400000)[0]
home=collections.defaultdict(set); bind=collections.defaultdict(set); selfof={}
for l in open(W+'/oracles/self_symbols.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1 and re.fullmatch('0[01][0-9a-f]{6}',p[0]): home[p[1]].add(int(p[0],16)); selfof[int(p[0],16)]=p[1]
for l in open(W+'/oracles/reloc_bindings.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1 and re.fullmatch('0[01][0-9a-f]{6}',p[1]): bind[p[0]].add(int(p[1],16))
# (2026-12-24) a table name without a binding: the class records of Fable.exe (RTTI manifest) give the address when the class has exactly one table
RT={}
for l in open(W+'/oracles/rtti-vtables-full.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>5 and p[5].startswith('.?A') and re.fullmatch('0[01][0-9a-f]{6}',p[1]): RT.setdefault('??_7'+p[5][4:]+'6B@',set()).add(int(p[1],16))
for k,v in RT.items():
    if len(v)==1 and k not in bind: bind[k]=set(v)
can=lambda n: re.sub(r'\?A0x[0-9a-f]{8}@','',n)   # names of an unnamed namespace: the hash and the namespace go, on both sides
H2=collections.defaultdict(set); B2=collections.defaultdict(set)
for k,v in RT.items(): B2[can(k)]|=v
for k,v in bind.items(): B2[can(k)]|=v
rows=[]
for b in re.split(r'\[pscustomobject\]@\{',open(W+'/build_candidates.ps1',encoding='utf-8-sig').read())[1:]:
    a=re.search(r"\bAddress = '(\w{8})'",b); s=re.search(r"\bSource = '([^']+)'",b); f=re.search(r"CompilerFlags = '([^']+)'",b)
    if a and s: rows.append((a[1].lower(),s[1],f[1] if f else '/O2 /Oy /W3'))
srcof={int(a,16):s for a,s,f in rows}
for v,s in srcof.items():
    if v in selfof: continue
    try: m=re.search(r'Leaf: (\S+)',open(W+'/src/compiled/'+s,errors='replace').read(6000))
    except OSError: continue
    if m and m[1][0] in '?@_': home[m[1]].add(v); selfof[v]=m[1]
for k,v in home.items(): H2[can(k)]|=v
have=set(open(T+'/tabrows.txt').read().split())
todo=[]
for a,s,f in rows:
    if a not in have: continue
    t=re.sub(r'//[^\n]*|/\*.*?\*/','',open(W+'/src/compiled/'+s,errors='replace').read(),flags=re.S).split('\n')
    t=[x.strip() for x in t if x.strip() and not x.strip().startswith(('#define','#undef','#pragma'))]
    if len(t)==1 and re.match(r'#include\s+"[^"]*\.cpp"',t[0]): continue     # thin row: its object is the one of the row it includes
    todo.append((f,a,s))
todo.sort(); G=[]
for f,a,s in todo:
    if G and G[-1][0]==f and len(G[-1][1])<30: G[-1][1].append((a,s))
    else: G.append((f,[(a,s)]))
G=[g for i,g in enumerate(G) if i%of==part]
cl=S+'/wine/vc71rtm/bin/cl.exe'; out=open(T+'/out_%d.tsv'%part,'w'); fail=open(T+'/fail_%d.txt'%part,'w'); D=T+'/obj%d'%part
def comp(f,L,tmo):
    os.makedirs(D,exist_ok=True)
    for x in glob.glob(D+'/*'): os.remove(x)
    with open(T+'/log%d'%part,'w') as lf:
        q=subprocess.Popen(['wine',cl,'/nologo','/c',*f.split(),'/I','Z:'+W+'/include','/I','Z:'+S+'/wine/vc71/include','/FoZ:'+D+'/']+['Z:'+W+'/src/compiled/'+s for a,s in L],stdout=lf,stderr=lf,stdin=subprocess.DEVNULL,start_new_session=True,cwd=W)
        try: q.wait(tmo)
        except subprocess.TimeoutExpired: os.killpg(q.pid,9); q.wait()
def read(a,obj):
    b=open(obj,'rb').read(); ns=struct.unpack_from('<H',b,2)[0]; sp,nsy=struct.unpack_from('<II',b,8); st=sp+18*nsy
    def nm(i):
        q=b[sp+18*i:sp+18*i+8]
        if q[:4]==b'\0\0\0\0': x=st+struct.unpack('<I',q[4:])[0]; return b[x:b.index(b'\0',x)].decode()
        return q.rstrip(b'\0').decode()
    i=0
    while i<nsy:
        name=nm(i); val,sec,ty,sc,aux=struct.unpack_from('<IhHBB',b,sp+18*i+8); i+=1+aux
        if not name.startswith('??_7') or sec<=0: continue
        hd=20+40*(sec-1); size,raw,rel=struct.unpack_from('<III',b,hd+16); nr=struct.unpack_from('<H',b,hd+32)[0]
        R={struct.unpack_from('<I',b,rel+10*j)[0]:struct.unpack_from('<I',b,rel+10*j+4)[0] for j in range(nr)}; A=B2.get(can(name)) if '?A0x' in name else None; cnt=(size-val)//4
        if not A or len(A)>1: out.write('%s\t%s\t%s\t%d\tNOADDR\t\n'%(a,name,'' if not A else ','.join('%08x'%x for x in A),cnt)); continue
        A=next(iter(A)); bad=[]
        for s in range(cnt):
            w=nm(R[val+4*s]) if val+4*s in R else '?'; got=rd(A+4*s)
            if w=='__purecall':
                if got!=0xbfea08: bad.append('%d:PURE:%08x:%s'%(s,got or 0,selfof.get(got,'')))
                continue
            w=can(w); H=H2.get(w,set())|H2.get(w.replace('??_E','??_G',1) if w[:4]=='??_E' else w,set())|B2.get(w,set())
            if got in H: continue
            if got==0xbfea08: k='STUB'
            elif H: k='OTHER'
            else: k='NOHOME'
            bad.append('%d:%s:%08x:%s'%(s,k,got or 0,w))
        nxt=rd(A+4*cnt)
        out.write('%s\t%s\t%08x\t%d\t%s\t%s\n'%(a,name,A,cnt,'OK' if not bad else 'BAD','|'.join(bad)))
    out.flush()
print(part,'groups',len(G),'files',sum(len(g[1]) for g in G),flush=True)
for k,(f,L) in enumerate(G):
    comp(f,L,90); left=[]
    for a,s in L:
        ob=D+'/'+os.path.basename(s).rsplit('.',1)[0]+'.obj'
        if os.path.exists(ob):
            try: read(a,ob)
            except Exception as e: fail.write(a+'\t'+repr(e)[:80]+'\n')
        else: left.append((a,s))
    for a,s in left:
        comp(f,[(a,s)],20); ob=D+'/'+os.path.basename(s).rsplit('.',1)[0]+'.obj'
        if os.path.exists(ob): read(a,ob)
        else: fail.write(a+'\t'+open(T+'/log%d'%part,errors='replace').read()[-200:].replace('\n',' ')+'\n'); fail.flush()
    if k%10==0: print(part,k,flush=True)
print(part,'DONE',flush=True)
