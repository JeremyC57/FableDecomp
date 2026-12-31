"""step6.py KIT ROWS.txt OBJDIR HEADOBJDIR STAGE_SRC_ROOT|- VT_GONE.tsv|- [TABLES] : the gate's step 6 (land_check.sh, "# 6. vtgate2") on trial objects, before a build.
vtgate2.py runs on every row object that defines a ??_7 (unwind and thin rows too), HEAD's object beside it when the verdict is not GATE2 OK, then vtbetter.py with the kit's VT_GONE.tsv; VTG_HEAD_BINDINGS =
HEAD's reloc_bindings.tsv; W = a tree with the kit's tables and texts. TABLES: folder with the kit's own reloc_bindings.tsv + self_symbols.tsv (step3b.sh leaves them in $S/tmp1/n1_step3b/rebuild/oracles);
without it they are made here: OBJDIR/../NAMES.tsv gives the kit's own names, the objects' own functions give the bindings, a home's HEAD names go when the kit renames it.
Ends "STEP6 ok N objects" or "STEP6 STOP n". ASK_A lines: a table without type descriptor that HEAD does not bind as a class table (needs VT_ACCEPT, A's yes)."""
import os,sys,re,glob,subprocess,shutil,struct,collections
from concurrent.futures import ThreadPoolExecutor
S=os.environ['S']; W=os.environ['W'].rstrip('/'); LC=W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'; CC=W+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py'
os.environ['L']=S+'/lanes/CB1'; os.environ.setdefault('CENSUS_CACHE',S+'/census/cache'); sys.path.insert(0,S+'/lanes/CB1/t'); import cmpx
kit,rf,od,hd,st,vg=sys.argv[1:7]; tb=sys.argv[7] if len(sys.argv)>7 else ''; rows=open(rf).read().split(); T=S+'/swarm/names1/tmp6_'+kit
if os.path.isdir(T): shutil.rmtree(T)
os.makedirs(T+'/out'); os.makedirs(T+'/tree/rebuild/oracles'); os.makedirs(T+'/tree/rebuild/src')
for x in os.listdir(W):
    if x not in('rebuild','.git'): os.symlink(W+'/'+x,T+'/tree/'+x)
for x in os.listdir(W+'/rebuild'):
    if x not in('oracles','src'): os.symlink(W+'/rebuild/'+x,T+'/tree/rebuild/'+x)
for x in os.listdir(W+'/rebuild/oracles'):
    if x not in('reloc_bindings.tsv','self_symbols.tsv'): os.symlink(W+'/rebuild/oracles/'+x,T+'/tree/rebuild/oracles/'+x)
comp=T+'/tree/rebuild/src/compiled'
if st=='-': os.symlink(W+'/rebuild/src/compiled',comp)
else:
    byd=collections.defaultdict(list)
    for a in rows: byd[a[:2],a[2:4]].append(a)
    os.makedirs(comp)
    for x in os.listdir(W+'/rebuild/src/compiled'):
        if x not in {k[0] for k in byd}: os.symlink(W+'/rebuild/src/compiled/'+x,comp+'/'+x); continue
        os.makedirs(comp+'/'+x)
        for y in os.listdir(W+'/rebuild/src/compiled/'+x):
            if (x,y) not in byd: os.symlink(W+'/rebuild/src/compiled/%s/%s'%(x,y),comp+'/%s/%s'%(x,y)); continue
            os.makedirs(comp+'/%s/%s'%(x,y)); new={os.path.basename(p):p for a in byd[x,y] for p in glob.glob(os.path.join(os.path.abspath(st),'rebuild/src/compiled',x,y,'*_%s.cpp'%a))}
            for f in os.listdir(W+'/rebuild/src/compiled/%s/%s'%(x,y)): os.symlink(new.get(f,W+'/rebuild/src/compiled/%s/%s/%s'%(x,y,f)),comp+'/%s/%s/%s'%(x,y,f))
sys.path.insert(0,S+'/swarm/names1')
O=T+'/tree/rebuild/oracles/'; HB=W+'/rebuild/oracles/reloc_bindings.tsv'
def leaf(p): m=re.search(r'(?m)^// Leaf: *(\S+)',open(p,encoding='latin1').read()); return m and m[1]
if tb:
    for f in('reloc_bindings.tsv','self_symbols.tsv'): shutil.copy(tb+'/'+f,O+f)
else:
    own={}; ss=[l.rstrip('\n').split('\t') for l in open(W+'/rebuild/oracles/self_symbols.tsv',encoding='latin1')]
    for a in rows:
        p=glob.glob(comp+'/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a)); n=leaf(p[0]) if p else None
        if n: own[a]=n
    old={q[0]:q[1] for q in ss if len(q)>1 and q[0] in own}
    open(O+'self_symbols.tsv','w',encoding='latin1').write(''.join('\t'.join([q[0],own.get(q[0],q[1])]+q[2:] if len(q)>1 else q)+'\n' for q in ss)+''.join('%s\t%s\n'%x for x in own.items() if x[0] not in old))
    exe=open(os.environ['FABLE_EXE'],'rb').read(); B=[]; ch={a for a in own if old.get(a,own[a])!=own[a]}; seen=set()
    for l in open(HB,encoding='latin1'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and q[1] in ch: continue
        B.append(l.rstrip('\n')); seen.add(tuple(q[:2]))
    import exeva
    for a in rows:
        o=od+'/%s.obj'%a; s=cmpx.sec(o,own[a]) if a in own and os.path.exists(o) else None
        for off,n,ty,add in exeva.rel(o,own[a]) if s else ():
            v=exeva.u32(int(a,16)+off); v=(v+int(a,16)+off+4 if ty==20 else v)-add&0xffffffff; k=(n,'%08x'%v)
            if n[:1] in '?_@' and k not in seen: seen.add(k); B.append('\t'.join(k+(a,)))
    open(O+'reloc_bindings.tsv','w',encoding='latin1').write('\n'.join(B)+'\n')
env=dict(os.environ,W=T+'/tree',FABLE_ROOT=T+'/tree',FABLE_REPO=T+'/tree',VTG_HEAD_BINDINGS=HB,PYTHONDONTWRITEBYTECODE='1')
def gate(o,f):
    r=subprocess.run(['nice','-n','19','python3','-B',LC+'/vtgate2.py',o],env=env,capture_output=True,text=True); open(f,'w').write(r.stdout+r.stderr); return (r.stdout.strip().split('\n') or [''])[-1]
defs=[a for a in rows if os.path.exists(od+'/%s.obj'%a) and re.search(rb'\?\?_7',open(od+'/%s.obj'%a,'rb').read()) and b'??_7' in b' '.join(n.encode('latin1') for n in __import__('exeva').defined(od+'/%s.obj'%a))]
miss=[a for a in rows if not os.path.exists(od+'/%s.obj'%a)]
with ThreadPoolExecutor(2) as ex: V=dict(zip(defs,ex.map(lambda a:gate(od+'/%s.obj'%a,T+'/out/vt_%s.txt'%a),defs)))
m=lambda p:[re.sub(r'A0x[0-9a-f]{8}','A0x',re.sub(r'^[0-9a-f]*\.obj ','',l)) for l in open(p,errors='replace') if not re.match(r'\s*[0-9]+ OK ',l)]
vgp=vg if vg!='-' else T+'/none.tsv'; stop=0; c=collections.Counter()
G=set() if vg=='-' else {l.split('\t')[0].lower() for l in open(vg) if re.match('[0-9a-f]{8}\t',l)}
def emit(e):
    f=T+'/out/vt_%s.txt'%e
    if os.path.exists(f): return
    o=od+'/%s.obj'%e
    if not os.path.exists(o):
        p=glob.glob(W+'/rebuild/src/compiled/%s/%s/*_%s.cpp'%(e[:2],e[2:4],e)); o=T+'/%s.obj'%e
        if not p: return
        sys.path.insert(0,S+'/swarm/names1'); import prove
        subprocess.run(['nice','-n','19','python3','-I',CC,p[0],o]+list(prove.flags(e)),cwd=W,capture_output=True,env=dict(os.environ,FABLE_ROOT=W,FABLE_REPO=W))
    if os.path.exists(o): gate(o,f)
for a in rows:
    if a not in V and a not in G: continue
    v=V.get(a,'')
    if v=='GATE2 OK' and a not in G: c['ok']+=1; continue
    h=hd+'/%s.obj'%a; f=T+'/out/vt_%s.txt'%a; hf=T+'/out/vthead_%s.txt'%a
    if v=='GATE2 OK': c['ok']+=1; continue
    if not os.path.exists(h): print(a,'STOP no HEAD object'); stop+=1; continue
    if a not in V: continue                      # the gate looks only at objects that still define a table
    gate(h,hf)
    if m(f)==m(hf): c['head']+=1; continue
    for e in subprocess.run(['python3',LC+'/vtbetter.py','--emitters',a,vgp],capture_output=True,text=True).stdout.split(): emit(e)
    r=subprocess.run(['python3',LC+'/vtbetter.py',a,hf,f,vgp,T+'/out'],env=dict(env,VTB_HEAD_OBJ=h),capture_output=True,text=True)
    if r.returncode==0: c['better']+=1; continue
    stop+=1; print('STOP',a,(r.stdout+r.stderr[-300:]).strip()[:1500])
    for l in open(f):
        if 'only the kit binds it' in l: print('  ASK_A',a,l.strip()[:200])
for a in miss: print('STOP',a,'no object')
print('STEP6 %s %s objects with a table %d: OK %d, HEAD verdict %d, better %d, without object %d'%('ok' if not stop+len(miss) else 'STOP %d'%(stop+len(miss)),kit,len(V),c['ok'],c['head'],c['better'],len(miss)))
