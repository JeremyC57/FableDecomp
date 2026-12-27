"""newdef.py KIT                                          (CB2's own folders)
newdef.py --objs DIR --rows FILE --src DIR --out DIR [--tree TREE]   (any builder)
Step 6b's other half, before the build is handed in: names that a row's new object defines and its HEAD object does not, thin rows inside the kit too.
A strong one must have no other definer at HEAD outside the row and the thin rows of its file; for a pick-any one the home (self_symbols.tsv) must not be strong.
--objs: ROW.new.obj and ROW.head.obj (a missing head object is compiled from HEAD); after a respell build that is the build folder's _work/obj.
--src: the kit's sources (searched below it for *ROW.cpp), to see which rows are thin rows. --out: a folder of your own for the lists and compiled HEAD objects.
--tree: your own HEAD tree (default FABLE_ROOT); it is only read. Prints NEWCLASH lines (cure them), HEADPAIR lines (the pair is there at HEAD already: name it in the README), SELECTION lines
(a function of the row changes strong -> pick-any: HOME_CHANGE.tsv), and NEWDEF ... clashes N; N has to be 0. Needs env (CENSUS_CACHE, LT) as for the other tools. About one minute for 100 rows."""
import sys,os,re,struct,subprocess,collections
from concurrent.futures import ThreadPoolExecutor
import glob
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; A=dict(zip(sys.argv[1::2],sys.argv[2::2])) if sys.argv[1].startswith('--') else {}
if A: K='kit'; G=os.path.abspath(A.get('--tree') or os.environ['FABLE_ROOT']); OB=os.path.abspath(A['--objs']); RF=os.path.abspath(A['--rows']); SR=os.path.abspath(A['--src']); OD=os.path.abspath(A['--out'])
else: K=sys.argv[1]; R=f'{L}/r/{K}'; G=S+'/wt_cb2_g'; OB=R+'/cmp'; RF=R+'/in.txt'; SR=R+'/e'; OD=R+'/nd'
os.chdir(G); SF={re.search(r'([0-9a-f]{8})\.cpp$',f)[1]:f for f in glob.glob(SR+'/**/*.cpp',recursive=True) if re.search(r'[0-9a-f]{8}\.cpp$',f)}
LTr='tools/decomp_pipeline/linux_lane/lane_tools'; KD=LTr+'/coordinator/kit'
E=dict(os.environ,FABLE_ROOT=G,W=G,ORPHAN_JOBS='2',PYTHONDONTWRITEBYTECODE='1')
rows=[l.split()[0].lower().replace('0x','') for l in open(RF) if l.strip()]
base=subprocess.run(['git','rev-parse','HEAD'],capture_output=True,text=True).stdout[:10]; C=(OD if A else f'{L}/sdcache/{K}')+'_'+base if not A else OD+'/head_'+base; os.makedirs(C,exist_ok=True); od=OD; os.makedirs(od,exist_ok=True)
NA=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",b))
    if 'Address' in kv: ent[kv['Address'].lower()]=kv
def comp(x):
    o=f'{C}/{x}.obj'; kv=ent.get(x)
    if kv and not os.path.exists(o):
        fl=[f for f in kv.get('CompilerFlags','').split() if f not in ('/O2','/Oy','/W3')]
        subprocess.run(['nice','-n','10','python3','-I',LTr+'/c32x/fx/cc.py','rebuild/src/compiled/'+kv['Source'],o]+fl,capture_output=True,env=E)
    return o if os.path.exists(o) else None
def coff(p):
    d=open(p,'rb').read(); _,nsec,_,symp,nsym,opt,_=struct.unpack_from('<HHIIIHH',d,0); strt=symp+nsym*18; nm={}; own={}; sel={}; i=0
    ch=[struct.unpack_from('<8sIIIIIIHHI',d,20+opt+k*40) for k in range(nsec)]
    while i<nsym:
        o=symp+i*18; r=d[o:o+8]; v,sec,typ,cls,na=struct.unpack_from('<IhHBB',d,o+8)
        if r[:4]==b'\0\0\0\0': off=struct.unpack_from('<I',r,4)[0]; n=d[strt+off:d.index(b'\0',strt+off)].decode('latin1')
        else: n=r.rstrip(b'\0').decode('latin1')
        nm[i]=n
        if cls==3 and na and sec>0 and v==0 and n.startswith('.'): sel[sec]=d[o+18+14]
        if cls==2 and sec>0: own[n]=sec
        i+=1+na
    kind={n:('pickany' if ch[s-1][9]&0x1000 and sel.get(s,2)!=1 else 'strong') for n,s in own.items()}
    def used(w):
        for k in range(nsec):
            if k+1==own.get(w) or not ch[k][9]&0x20: continue
            for j in range(ch[k][7]):
                if nm.get(struct.unpack_from('<IIH',d,ch[k][5]+10*j)[1])==w: return next((n for n,s in own.items() if s==k+1),'?')
        return None
    return kind,used

N=collections.defaultdict(list); K_={}; par={}; HD={}
for a in rows:
    n=f'{OB}/{a}.new.obj'; h=f'{OB}/{a}.head.obj'
    if not os.path.exists(n): print('no object',a); continue
    if not os.path.exists(h): h=comp(a)
    K_[a]=coff(n)[0]; H=coff(h)[0] if h else {}; HD[a]=H
    m=re.search(r'#include "\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',open(SF[a],errors='replace').read() if a in SF else ''); par[a]=m[1] if m else None
    for s,k in K_[a].items():
        if s not in H and not s.startswith(('??_C@','??_R','__real@')) and '?A0x' not in s: N[s].append((a,k))
        elif s in H and H[s]!=k: print('SELECTION',a,H[s],'->',k,s[:110])
def fam(a):   # 2026-12-26: through thin rows of thin rows
    while par.get(a): a=par[a]
    return a
self_={}
for l in open('rebuild/oracles/self_symbols.tsv',encoding='utf-8',errors='replace'):
    q=l.split('\t')
    if len(q)>1: self_.setdefault(q[1],q[0].lower())
bad=0; st=[s for s,v in N.items() if any(k=='strong' for _,k in v)]
open(od+'/sym.txt','w').write(''.join(s+'\n' for s in sorted(st)))
D=collections.defaultdict(set)
if st:
    r=subprocess.run([sys.executable,KD+'/orphan_check.py','--symbols',od+'/sym.txt',od,od,'-','-']+sorted(rows),capture_output=True,text=True,env=E)
    if r.returncode: print('census failed',r.stdout[-300:]+r.stderr[-300:]); sys.exit(1)
    for l in open(od+'/ORPHANS.tsv').read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)>3 and q[2]=='defines': D[q[0]].add(q[1].lower())
for s,v in sorted(N.items()):
    fams={fam(a) for a,_ in v}; ks={k for _,k in v}
    if 'strong' in ks and len(fams)>1: bad+=1; print('NEWCLASH in the kit:',s[:110],v)
    if s in st:
        x=[y for y in D[NA(s)] if y not in {a for a,_ in v} and fam(y) not in fams and not (y in K_ and s not in K_[y])]
        hp=any(s in (HD.get(f) if f in HD else coff(comp(f))[0] if comp(f) else {}) for f in fams)
        h=self_.get(s)
        if x and not hp and h and comp(h) and coff(comp(h))[0].get(s)=='strong': hp=True   # 2026-12-26: the home itself is strong at HEAD, so the pair stands there already (its file changes, the names do not)
        if x and hp: print('HEADPAIR strong',s[:110],[a for a,_ in v],'also defined in',x)
        elif x: bad+=1; print('NEWCLASH strong',s[:110],[a for a,_ in v],'also defined in',x)
    else:
        h=self_.get(s)
        if h and h not in {a for a,_ in v}:
            k=K_[h].get(s) if h in K_ else (coff(comp(h))[0].get(s) if comp(h) else None)
            if k=='strong': bad+=1; print('NEWCLASH pick-any',s[:110],[a for a,_ in v],'home',h,'strong')
print(f'NEWDEF {K} base {base} new names {len(N)} strong {len(st)} clashes {bad}')
