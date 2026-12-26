"""cop.py ADDR OBJ [-v] : every function the object holds besides the row, and every class table. Function: its landed home by self_symbols
(or no home), bytes against that home, each address field: symbol, retail target in the home, the landed self of that target. Table: address
from the row's own relocation, slot by slot: emitted symbol against the landed self of retail's slot. Prints only what disagrees (-v: all)."""
import os,struct,sys,collections
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(a,k):
    for vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
    return b''
SS={}; AD=collections.defaultdict(list); BI=collections.defaultdict(set)
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    nm=(q[1] or (q[3] if len(q)>3 else '')) if len(q)>1 else ''
    if nm: SS[q[0]]=nm; AD[nm].append(q[0])
import glob,re
for f in glob.glob('rebuild/src/compiled/*/*/*.cpp'):
    a=f[-12:-4]
    if a in SS or not re.match('[0-9a-f]{8}$',a): continue
    m=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read()); 
    if m: SS[a]=m[1]; AD[m[1]].append(a)
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: BI[q[0]].add(q[1])
def one(a,p,v):
    D=open(p,'rb').read(); s,y=coff(p); src=None; bad=0
    def body(k): sz,pr=struct.unpack_from('<II',D,20+40*k+16); return D[pr:pr+sz]
    def chk(nm,k,b,home):
        r=rd(int(home,16),len(b)); m={q for ra,i,t in s[k]['rel'] for q in range(ra,ra+4)}; w=[q for q in range(len(b)) if q not in m and (q>=len(r) or b[q]!=r[q])]; R=[]
        if not w:
            for ra,i,t in s[k]['rel']:
                g=y[i]['name']; ad='%08x'%((struct.unpack('<I',r[ra:ra+4])[0]-(struct.unpack('<I',b[ra:ra+4])[0])+(int(home,16)+ra+4 if t==20 else 0))&0xffffffff)
                if 'except_list' in g or g=='??3@YAXPAX@Z' and ad=='00bfe9bc' or g.startswith(('$','__real','??_C')): continue
                ok = SS.get(ad)==g if ad in SS else (ad in BI.get(g,()))
                R.append((ok,g,ad,SS.get(ad,'(no self; bound: %s)'%','.join(sorted(BI.get(g,()))[:3]))))
        return w,R
    tabs={}
    for x in y.values():
        k=x['sec']-1
        if k<0 or x.get('cls',2)!=2 and False: continue
        nm=x['name']
        if nm.startswith(('.','$','@comp','@feat','??_C','__real')) : continue
        b=body(k)
        if nm.startswith('??_7') or nm.startswith('??_R'): tabs[nm]=k; continue
        if not s[k]['name'].startswith('.text') if 'name' in s[k] else False: continue
        self_=(SS.get(a)==nm); homes=[a] if self_ else AD.get(nm,[])
        if not homes:
            if v: print('  no home  ',nm[:120])
            continue
        for h in homes:
            w,R=chk(nm,k,b,h)
            if w: print('  DIFFERS  ',h,nm[:110],'from +%x'%w[0]); bad+=1; continue
            for ok,g,ad,se in R:
                if not ok: print('  TARGET   ',h,nm[:60],'uses',g[:110],'at',ad,'= self',se[:110]); bad+=1
                elif v: print('  ok       ',h,nm[:60],g[:80],ad)
                if self_ and g.startswith('??_7'): src=src or {}; src[g]=ad
    for g,k in tabs.items():
        ad=(src or {}).get(g)
        if not ad: print('  table without an address',g); continue
        for ra,i,t in s[k]['rel']:
            va='%08x'%struct.unpack('<I',rd(int(ad,16)+ra,4))[0]; e=y[i]['name']
            if e.startswith('??_E'):
                z=[x for x in y.values() if x['name']==e.replace('??_E','??_G',1) and x['sec']>0]
                if z:
                    w,R=chk(z[0]['name'],z[0]['sec']-1,body(z[0]['sec']-1),va); print('  deleting destructor',va,SS.get(va,'?')[:100],'EQUAL' if not w else 'DIFFERS +%x'%w[0],[(ok,g,ad,se) for ok,g,ad,se in R if not ok],'calls',[(g,ad) for ok,g,ad,se in R]); bad+=bool(w)+sum(not q[0] for q in R); continue
            if va in SS and SS[va]!=e: print('  SLOT     ',g,ad,'slot',ra//4,'emits',e[:90],'retail',va,SS.get(va,'?')[:90]); bad+=1
    return bad
v='-v' in sys.argv; A=[x for x in sys.argv[1:] if x!='-v']
for i in range(0,len(A),2): print('##',A[i],SS.get(A[i],'(no self)')[:110]); print('  bad',one(A[i],A[i+1],v))
