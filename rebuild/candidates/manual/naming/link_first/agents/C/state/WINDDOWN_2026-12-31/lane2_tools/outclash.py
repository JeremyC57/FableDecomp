"""outclash.py KIT [MAXOBJ] : gate step 6b ahead of the build, on rk1's objects (r/KIT/cmp/ROW.new.obj, ren.txt): landed objects outside the kit that define a new own name -> compiled into sdcache/KIT_<base> (pre6 takes them),
prints CLASH lines: strong home beside any copy, or a used copy with other bytes. Tree: wt_cb2_g (HEAD), read only. More than MAXOBJ (default 4000) definers of one name: not all are read, so the run counts it as a clash and stops (main, 2026-12-30, C_ONE_15: 12 copies were missed with 40)."""
import sys,os,re,struct,subprocess,collections
from concurrent.futures import ThreadPoolExecutor
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; K=sys.argv[1]; MX=int(sys.argv[2]) if len(sys.argv)>2 else 4000; R=f'{L}/r/{K}'; G=S+'/wt_cb2_g'; os.chdir(G)
LTr='tools/decomp_pipeline/linux_lane/lane_tools'; KD=LTr+'/coordinator/kit'
E=dict(os.environ,FABLE_ROOT=G,W=G,ORPHAN_JOBS='2',PYTHONDONTWRITEBYTECODE='1')
ren=dict(l.rstrip('\n').split('=',1) for l in open(R+'/ren.txt') if '=' in l); rows=open(R+'/all.txt').read().split()
base=subprocess.run(['git','rev-parse','HEAD'],capture_output=True,text=True).stdout[:10]; C=f'{L}/sdcache/{K}_{base}'; os.makedirs(C,exist_ok=True); od=R+'/oc'; os.makedirs(od,exist_ok=True)
NA=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
# 2026-12-26: gate step 6b also reads a row without a line in self_symbols.tsv as a new self, whatever its name (009c2fd0, 009e2890, 00bfbc50 of C_SHADERTAB_1): name from the trial's EQUAL line
HS={l.split('\t')[0] for l in open('rebuild/oracles/self_symbols.tsv')}; EQN={}
for f in ('tall','try.out'):
    if os.path.exists(R+'/'+f):
        for l in open(R+'/'+f,errors='replace'):
            m=re.match(r'([0-9a-f]{8}) EQUAL (\S+)$',l.rstrip())
            if m: EQN.setdefault(m[1],m[2])
nov=[a for a in rows if a not in ren and a not in HS]; ren.update({a:EQN[a] for a in nov if a in EQN})
if [a for a in nov if a not in EQN]: print('NOTE no name for',*[a for a in nov if a not in EQN])
def coff(p):
    d=open(p,'rb').read(); _,nsec,_,symp,nsym,opt,_=struct.unpack_from('<HHIIIHH',d,0); strt=symp+nsym*18; nm={}; own={}; sel={}; weak=[]; i=0
    ch=[struct.unpack_from('<8sIIIIIIHHI',d,20+opt+k*40) for k in range(nsec)]
    while i<nsym:
        o=symp+i*18; r=d[o:o+8]; v,sec,typ,cls,na=struct.unpack_from('<IhHBB',d,o+8)
        if r[:4]==b'\0\0\0\0': off=struct.unpack_from('<I',r,4)[0]; n=d[strt+off:d.index(b'\0',strt+off)].decode('latin1')
        else: n=r.rstrip(b'\0').decode('latin1')
        nm[i]=n
        if cls==3 and na and sec>0 and v==0 and n.startswith('.'): sel[sec]=d[o+18+14]
        if cls==2 and sec>0: own[n]=sec
        if cls==105 and na: weak.append((n,struct.unpack_from('<I',d,o+18)[0]))
        i+=1+na
    kind={n:('pickany' if ch[s-1][9]&0x1000 and sel.get(s,2)!=1 else 'strong') for n,s in own.items()}
    def used(w):   # 2026-12-27: class tables (.rdata) and weak aliases (??_E -> ??_G) count as use too; only debug sections do not (0x00AF7B60 was read as unused)
        W={w}|{x for x,i in weak if nm.get(i)==w}
        for k in range(nsec):
            if k+1==own.get(w) or ch[k][0].startswith(b'.debug'): continue
            for j in range(ch[k][7]):
                if nm.get(struct.unpack_from('<IIH',d,ch[k][5]+10*j)[1]) in W: return next((n for n,s in own.items() if s==k+1),'?')
        return None
    return kind,used
# main, 2026-12-30 (C_NR402_1): step 6b also reads every symbol that a row's object at HEAD defines strong and its new object pick-any (strongdef_check.py, "selection 1 -> 2"), not only the new own names
P=sorted(ren.items()); SEL=set(); noh=[]
for a in rows:
    h,o=f'{R}/cmp/{a}.head.obj',f'{R}/cmp/{a}.new.obj'
    if not (os.path.exists(h) and os.path.exists(o)): noh.append(a); continue
    k0,k1=coff(h)[0],coff(o)[0]
    for s,k in sorted(k1.items()):
        if k0.get(s,k)!=k and not s.startswith(('$','.')) and ren.get(a)!=s: P.append((a,s)); SEL.add((a,s)); print(f'SELECTION {a} {k0[s]} -> {k} {s[:150]}')   # pickany -> strong too (C_CPPFORM_1): then every copy outside is a CLASH
if noh: print('NOTE no pair of objects, selection not read:',*noh)
open(od+'/sym.txt','w').write(''.join(s+'\n' for s in sorted({s for _,s in P})))
r=subprocess.run([sys.executable,KD+'/orphan_check.py','--symbols',od+'/sym.txt',R,od,'-','-']+sorted(rows),capture_output=True,text=True,env=E); open(od+'/log.txt','w').write(r.stdout+r.stderr)
if r.returncode: print('census failed',od+'/log.txt'); sys.exit(1)
D=collections.defaultdict(set)
for l in open(od+'/ORPHANS.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[2]=='defines': D[q[0]].add(q[1].lower())
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",b))
    if 'Address' in kv: ent[kv['Address'].lower()]=kv
KR=set(open(R+'/in.txt').read().split()) if os.path.exists(R+'/in.txt') else set()
INC=[]   # 2026-12-27: a kit with headers: the outside rows are compiled with the kit's headers (a whole copy of the include tree, because a quote include finds HEAD's neighbour first), in a cache of its own; pre6 does it in the kit's tree
_h=sorted(os.path.join(d,f) for d,_,fs in os.walk(R+'/inc') for f in fs if f.endswith('.h'))
if _h:
    import hashlib,shutil
    k=hashlib.sha1(b''.join(f.encode()+open(f,'rb').read() for f in _h)).hexdigest()[:10]; C=f'{C}_h{k}'; os.makedirs(C,exist_ok=True); V=f'{L}/tmp/ovinc_{K}'
    shutil.rmtree(V,ignore_errors=True); shutil.copytree('rebuild/include',V); shutil.copytree(R+'/inc',V,dirs_exist_ok=True); INC=['-I'+V]; print(f'HEADERS {len(_h)} of the kit, include copy {V}')
def comp(x):
    o=f'{C}/{x}.obj'; kv=ent.get(x)
    if kv and x not in KR:   # 2026-12-26: a landed thin row on a source of the kit (respell_batch --model builds it again): its object is the new one of the parent
        m=re.search(r'(?m)^#include "[./]*src/compiled/\S*_([0-9a-f]{8})\.cpp"',open('rebuild/src/compiled/'+kv['Source'],errors='replace').read())
        if m and m[1] in KR and os.path.exists(f'{R}/cmp/{m[1]}.new.obj'): print(f'THROUGH {x} -> {m[1]}'); return f'{R}/cmp/{m[1]}.new.obj'
    if kv and not os.path.exists(o):
        fl=[f for f in kv.get('CompilerFlags','').split() if f not in ('/O2','/Oy','/W3')]
        subprocess.run(['nice','-n','10','python3','-I',LTr+'/c32x/fx/cc.py','rebuild/src/compiled/'+kv['Source'],o]+fl+INC,capture_output=True,env=E)
    return o if os.path.exists(o) else None
todo={}; cut=0
for a,n in P:
    MXa=MX
    xs=sorted(D.get(NA(n),()));
    if len(xs)>MXa: cut+=1; print(f'CLASH {a} not all definers read: {len(xs)}, {MXa} read: {n[:90]}')
    todo[(a,n)]=xs[:MXa]
with ThreadPoolExecutor(2) as ex: list(ex.map(comp,sorted({x for v in todo.values() for x in v})))
LO={}   # 2026-12-31 (C_ONE_13, 005cc6c0): the linker takes the first pick-any definition, so a differing copy that stands in front of its home in link_order.txt is a stop, used or not; so is one whose place is not known
for i,l in enumerate(open('rebuild/oracles/link_order.txt'),1): LO.setdefault(l.split()[0].lower() if l.split() else '',i)
bad=0; seen=0
for (a,n),xs in sorted(todo.items()):
    h=f'{R}/cmp/{a}.new.obj'
    if not xs or not os.path.exists(h): continue
    hk=coff(h)[0].get(n)
    for x in xs:
        o=comp(x)
        if not o: print('NOOBJ',x); continue
        if os.path.samefile(o,h): print(f'SAMEUNIT {x} is a thin row of {a}, read by no gate step against its own parent (strongdef_check.py, line 14)'); continue   # 2026-12-26, 00bc5e10
        k,used=coff(o); seen+=1
        if n not in k: continue
        if hk=='strong' or k[n]=='strong': bad+=1; print(f'CLASH {a} {hk} v {x} {k[n]} {n[:110]}'); continue
        c=subprocess.run([sys.executable,KD+'/comdat_cmp.py',n,h,o],capture_output=True,text=True).stdout
        if 'DIFFERENT' in c.split('\n')[-2:][0] or c.rstrip().endswith('DIFFERENT'):
            u=used(n)
            print(f"{'CLASH' if u else 'unused'} {a} v {x} other bytes, {'used in '+u[:80] if u else 'not used'}: {n[:110]}{' [selection change]' if (a,n) in SEL else ''}"); bad+=bool(u)
            if not (LO.get(a,1<<30)<LO.get(x,0)): bad+=not u; print(f'CLASH {a} v {x} BEFORE HOME: line of the home {LO.get(a)}, of the copy {LO.get(x)}: {n[:110]}')
print(f'OUTCLASH {K} base {base} names {len(set(ren.values()))} selection changes {len(SEL)} objects read {seen} clashes {bad+cut}')
if INC: shutil.rmtree(V,ignore_errors=True)
