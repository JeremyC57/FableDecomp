#!/usr/bin/env python3
"""hdrcmp.py NEWHEADER SYMBOL ADDR OUT.tsv [--list] [--jobs=N] [--rows=FILE]: proof for an unconditional line in a shared header.
Finds every catalog row that sees the header (through other headers and through rows that take in another row's .cpp), compiles each one twice from
the same tree (as it stands; with NEWHEADER in front of rebuild/include, FABLE_HDR_OVERLAY) and writes one line per row:
  row, how the header is reached, copy_before, copy_after, own_function, other_sections
copy_*: SYMBOL in the object against Fable.exe at ADDR: `equal`, `differs`, `none` (no copy), bytes with the relocation fields and every called name's address.
own_function: `same` when the row's own function has the same bytes and the same names. other_sections: `same`, or each section (debug data left out)
that is gone, new, or has other bytes or other names. Rows that are in OUT.tsv already are not compiled again.
--pairs=DIR: read DIR/<row>.head.obj and DIR/<row>.new.obj (the pair a kit build compiled) instead of compiling; with --rows=FILE for the kit's rows.
Run in a clean tree. FABLE_ROOT = the tree, FABLE_EXE = Fable.exe, LT = lane_tools, WORK = a folder for objects."""
import sys,os,re,subprocess,csv,struct,shutil,collections; sys.dont_write_bytecode=True
from concurrent.futures import ThreadPoolExecutor
a=[x for x in sys.argv[1:] if not x.startswith('--')]; o=dict((x[2:].split('=',1)+[''])[:2] for x in sys.argv[1:] if x.startswith('--'))
new,SYM,AD,OUT=a; W=os.environ['FABLE_ROOT']; LT=os.environ['LT']; WK=os.environ['WORK']; os.chdir(W); C='rebuild/src/compiled/'; I='rebuild/include/'
sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']; import decl_check as DC, census_pairs as CP
from objeq_rename import N
hdr=new[new.replace('\\','/').rindex('/engine/')+1:]; ov=new[:-len(hdr)-1]; ent=CP.catalog('.'); src={v['Source'].replace('\\','/'):k for k,v in ent.items()}
inc=re.compile(r'^\s*#\s*include\s*"([^"]+)"',re.M); txt={}
for root in(I,C):
    for d,_,fs in os.walk(root):
        for f in fs:
            if f.endswith(('.h','.hpp','.inl','.cpp')): p=os.path.join(d,f); txt[p]=inc.findall(open(p,encoding='utf-8',errors='replace').read())
def res(p,i):
    for c in(os.path.normpath(os.path.join(os.path.dirname(p),i)),os.path.normpath(I+i)):
        if c in txt: return c
up=collections.defaultdict(set)
for p,v in txt.items():
    for i in v:
        t=res(p,i)
        if t: up[t].add(p)
via={os.path.normpath(I+hdr):''}; q=list(via)
while q:
    t=q.pop()
    for p in up[t]:
        if p not in via: via[p]=t; q.append(p)
R={}
for p in via:
    k=src.get(p[len(C):]) if p.startswith(C) else None
    if k: R[k]='row source' if via[p].startswith(C) else os.path.basename(via[p])
H=[p for p in via if p.startswith(I)]; print(f'{hdr}: seen by {len(R)} rows ({sum(v=="row source" for v in R.values())} of them through another row\'s source) and {len(H)-1} other headers')
if 'rows' in o: R={k:v for k,v in R.items() if k in set(open(o['rows']).read().split())}
if 'list' in o: print('\n'.join(sorted(R))); sys.exit()
SF={}; ADR={}
for l in open('rebuild/oracles/reloc_bindings.tsv',encoding='utf-8'):
    f=l.rstrip('\n').split('\t')
    if len(f)>1 and re.fullmatch('[0-9a-f]{8}',f[1]): ADR.setdefault(f[0],int(f[1],16))
for l in open('rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    f=l.rstrip('\n').split('\t')
    if len(f)>1 and re.fullmatch('[0-9a-f]{8}',f[0]): SF[f[0]]=f[1]; ADR[f[1]]=int(f[0],16)
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; ns,=struct.unpack_from('<H',E,pe+6); so=pe+24+struct.unpack_from('<H',E,pe+20)[0]; SEC=[struct.unpack_from('<IIII',E,so+40*i+8) for i in range(ns)]
def ex(v,n):
    v-=0x400000
    for vs,va,rs,ro in SEC:
        if va<=v<va+max(vs,rs): return E[ro+v-va:ro+v-va+n]
def sect(p):
    s,y=DC.read(p); return {k:(s[i]['size'],s[i]['raw'],[(o,t,N(y[j]['name']) if y[j]['name'][0]!='$' else '$') for o,j,t in s[i]['rel']]) for k,i in DC._key(s).items() if not k[1].startswith('.debug')}
def copy(Q):
    r=[v for k,v in Q.items() if k[2]==SYM]
    if not r: return 'none'
    n,raw,rel=r[0]; b=bytearray(raw[:n]); v=int(AD,16)
    while b and b[-1] in(0x90,0xcc) and not any(x[0]>=len(b)-5 for x in rel): b.pop()
    x=bytearray(ex(v,len(b)))
    for off,t,nm in rel:
        a_=ADR.get(nm)
        if a_ is None: return 'differs (no address: %s)'%nm
        w=struct.unpack_from('<I',x,off)[0]; add=struct.unpack_from('<I',b,off)[0]; w=(w+v+off+4)&0xffffffff if t==0x14 else w
        if w!=(a_+add)&0xffffffff: return 'differs (%s)'%nm
        b[off:off+4]=x[off:off+4]=b'\0\0\0\0'
    return 'equal' if b==x else 'differs (bytes)'
def cc(k,p,over):
    e={**os.environ}; e.pop('FABLE_HDR_OVERLAY',None)
    if over: e['FABLE_HDR_OVERLAY']=ov
    r=subprocess.run([sys.executable,'-I',LT+'/c32x/fx/cc.py',C+ent[k]['Source'].replace('\\','/'),p]+(ent[k].get('CompilerFlags') or '').split(),capture_output=True,text=True,env=e); return None if r.returncode==0 else r.stdout
def one(k):
    h,n=f'{WK}/{k}.h.obj',f'{WK}/{k}.n.obj'
    if 'pairs' in o:
        for p,x in((h,'head'),(n,'new')): shutil.copy(f"{o['pairs']}/{k}.{x}.obj",p)
    for p,x in(() if 'pairs' in o else ((h,0),(n,1))):
        m=cc(k,p,x)
        if m: return [k,R[k],'COMPILE FAILS '+('after' if x else 'before'),' '.join(m.split('\n')[1:3])[:200],'','']
    A,B=sect(h),sect(n); os.remove(h); os.remove(n); D=[(x,'gone' if x not in B else 'new' if x not in A else 'other names' if A[x][:2]==B[x][:2] else 'other bytes') for x in sorted(set(A)|set(B),key=str) if A.get(x)!=B.get(x)]
    me=SF.get(k)
    if not any(x[2]==me for x in A):   # no line in self_symbols.tsv: the row's `// Leaf:` comment, a full symbol or a short name that one function of the object has
        m=re.search(r'//\s*Leaf:\s*(\S+)',open(C+ent[k]['Source'].replace('\\','/'),encoding='utf-8',errors='replace').read()); c=[x[2] for x in A if m and isinstance(x[2],str) and (x[2]==m[1] or x[2].startswith('?'+m[1]+'@'))]; me=c[0] if len(c)==1 else None
    own='same' if me and any(x[2]==me for x in A) and not any(x[2]==me for x,_ in D) else 'CHANGED' if me and any(x[2]==me for x in A) else 'not found by name'
    return [k,R[k],copy(A),copy(B),own,'; '.join(f'{w} {x[2] or x[1]}' for x,w in D if x[2]!=SYM) or 'same']
os.makedirs(WK,exist_ok=True); done=set()
if os.path.exists(OUT): done={l.split('\t')[0] for l in open(OUT)}
else: open(OUT,'w').write('row\theader_reached_through\tcopy_before\tcopy_after\town_function\tother_sections\n')
with ThreadPoolExecutor(int(o.get('jobs') or 1)) as P, open(OUT,'a') as f:
    for r in P.map(one,sorted(set(R)-done)): f.write('\t'.join(r)+'\n'); f.flush()
L=sorted(l.rstrip('\n').split('\t') for l in open(OUT).read().splitlines()[1:]); open(OUT,'w').write('row\theader_reached_through\tcopy_before\tcopy_after\town_function\tother_sections\n'+'\n'.join('\t'.join(x) for x in L)+'\n')
for c,n in collections.Counter((x[2][:40],x[3][:40],x[4],x[5][:160]) for x in L).most_common(): print(n,*c,sep='  |  ')
