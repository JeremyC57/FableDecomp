"""swfind.py OUTDIR ROW... : rows whose class tables come from shared headers but miss virtual functions that stand behind a switch of the header: adds the switches (from the declarations of the
functions Fable.exe has in the wrong slots), compiles, repeats; prints ROW, tables before/after, switches, own function SAME or not, what stays open. Texts go to OUTDIR/ROW.cpp"""
import os,sys,re,struct,collections,pickle,glob,subprocess,time
L=os.environ['L']; LT=os.environ['LT']; S=os.environ.get('S') or L.rsplit('/lanes',1)[0]; G=S+'/wt_coord/rebuild'; OUT=sys.argv[1]; os.makedirs(OUT,exist_ok=True)
os.environ['FABLE_ROOT']=os.environ.get('SWROOT',L+'/tt/tree'); os.chdir(S+'/wt_coord'); sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']; sys.dont_write_bytecode=True
import decl_check as DC, census_pairs as CP
from objeq_rename import N
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
SEC=[struct.unpack_from('<IIII',d,o+40*k+8) for k in range(n)]
def rd(v):
    for vs,va,rs,rp in SEC:
        if va+0x400000<=v<va+0x400000+rs-3: return struct.unpack_from('<I',d,rp+v-va-0x400000)[0]
T0=0x401000; T1=SEC[0][1]+0x400000+SEC[0][0]
C=L+'/r/swhome.pkl'
if not os.path.exists(C):
    home=collections.defaultdict(set); own={}
    for l in open(G+'/oracles/self_symbols.tsv',errors='replace'):
        p=l.rstrip('\n').split('\t')
        if len(p)>1 and re.fullmatch('0[01][0-9a-f]{6}',p[0]): home[p[1]].add(int(p[0],16)); own[int(p[0],16)]=p[1]
    for l in open(G+'/oracles/reloc_bindings.tsv',errors='replace'):
        p=l.rstrip('\n').split('\t')
        if len(p)>1 and re.fullmatch('0[01][0-9a-f]{6}',p[1]): home[p[0]].add(int(p[1],16))
    for f in glob.glob(G+'/src/compiled/*/*/*.cpp'):
        a=re.search(r'_(0[0-9a-f]{7})\.cpp$',f)
        if a:
            m=re.search(r'Leaf: ([?@_]\S+)',open(f,errors='replace').read(5000))
            if m: own.setdefault(int(a[1],16),m[1]); home[m[1]].add(int(a[1],16))
    pickle.dump((dict(home),own),open(C,'wb'))
home,own=pickle.load(open(C,'rb')); home=collections.defaultdict(set,home)
def tables(obj):
    b=open(obj,'rb').read(); sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; out=[]
    def nm(i):
        q=b[sp+18*i:sp+18*i+8]
        if q[:4]==b'\0\0\0\0': x=st+struct.unpack('<I',q[4:])[0]; return b[x:b.index(b'\0',x)].decode()
        return q.rstrip(b'\0').decode()
    i=0
    while i<ny:
        name=nm(i); val,sec,ty,sc,aux=struct.unpack_from('<IhHBB',b,sp+18*i+8); i+=1+aux
        if not name.startswith('??_7') or sec<=0: continue
        hd=20+40*(sec-1); size,raw,rel=struct.unpack_from('<III',b,hd+16); nr=struct.unpack_from('<H',b,hd+32)[0]
        R={struct.unpack_from('<I',b,rel+10*j)[0]:struct.unpack_from('<I',b,rel+10*j+4)[0] for j in range(nr)}; cnt=(size-val)//4
        A=home.get(name,set())
        if len(A)!=1: out.append((name,None,cnt,[],[])); continue
        A=next(iter(A)); bad=[]; ren=[]
        for s in range(cnt):
            w=nm(R[val+4*s]) if val+4*s in R else '?'; g=rd(A+4*s) or 0
            if w=='__purecall':
                if g!=0xbfea08: bad.append((s,g,w))
                continue
            H=set(home.get(w,()))|(set(home.get('??_G'+w[4:],())) if w[:4]=='??_E' else set())
            if g in H: continue
            o_=own.get(g,'')
            if not H and (not o_ or fn(o_)==fn(w)): ren.append((s,g,w)); continue
            bad.append((s,g,w))
        s=cnt; miss=[]
        while (rd(A+4*s) or 0)==0xbfea08 or T0<=(rd(A+4*s) or 0)<T1:
            g=rd(A+4*s); miss.append((s,g,'-'))
            s+=1
            if s>cnt+120 or home_tab(A+4*s): break
        if miss and home_tab(A+4*cnt): miss=[]
        out.append((name,A,cnt,bad+miss,ren))
    return out
HT=None
def home_tab(a):
    global HT
    if HT is None:
        HT={x for k,v in home.items() if k.startswith('??_7') for x in v}
        for l in open('ghidra_out/rtti-vtables.tsv',errors='replace') if os.path.exists('ghidra_out/rtti-vtables.tsv') else []:
            for x in re.findall(r'\b0?1[23][0-9a-f]{5}\b',l.lower()): HT.add(int(x,16))
    return a in HT
def fn(m):
    if m[:4] in('??_G','??_E') or m[:3]=='??1': return '~'
    x=re.match(r'\?(\w+)@',m); return x and x[1] or m
def cls(m):
    m=re.sub(r'^\?\?(_G|_E|1|0)','?x@',m); p=m[1:].split('@@')[0].split('@'); return p[1:]
HX={}
def decls(c):          # function name -> list of switch sets
    if c in HX: return HX[c]
    r=collections.defaultdict(list); fs=[f'rebuild/include/engine/{"_".join(reversed(c))}.h',f'rebuild/include/engine/{c[0]}.h'] if c else []
    for f in dict.fromkeys(fs):
        if not os.path.exists(f): continue
        st=[]
        for l in open(f,errors='replace'):
            t=l.strip(); m=re.match(r'#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)',t)
            if m:
                k,x=m[1],re.sub(r'//.*|/\*.*','',m[2]).strip()
                if k=='ifdef': st.append([(1,f'defined({x})')])
                elif k=='ifndef': st.append([(0,f'defined({x})')])
                elif k=='if': st.append([(1,x)])
                elif k=='elif' and st: st[-1]=[(0,y) for s,y in st[-1]]+[(1,x)]
                elif k=='else' and st: st[-1]=[(0,y) for s,y in st[-1]]
                elif k=='endif' and st: st.pop()
                continue
            if t.startswith('//'): continue
            t=re.sub(r'//.*','',t)
            for x in re.findall(r'(~?\w+)\s*\(',t):
                if 'virtual' in t or x[0]=='~': r['~' if x[0]=='~' else x].append([c_ for lv in st for c_ in lv])
    HX[c]=r; return r
ent=CP.catalog('.')
def ev(x,have):
    x=re.sub(r'defined\s*\(?\s*(\w+)\s*\)?',lambda m:' True ' if m[1] in have or m[1]=='_MSC_VER' else ' False ',x); x=x.replace('&&',' and ').replace('||',' or ').replace('!',' not '); x=re.sub(r'\b(?!True|False|and|or|not)[A-Za-z_]\w*','0',x)
    try: return bool(eval(x))
    except Exception: return False
def need(conds,have):       # switches to add so that the declaration is seen; None = not possible by adding single switches
    add=[]
    for s,x in conds:
        v=ev(x,have)
        if s==0:
            if v and 'FABLE_ENGINE' not in x: return None
        elif not v:
            m=re.findall(r'defined\s*\(?\s*(\w+)',x)
            if '||' in x: return None
            for y in m:
                if not re.search(r'!\s*defined\s*\(?\s*'+y,x) and y not in have: add.append(y)
            if not ev(x,have|set(add)): return None
    for s,x in conds:
        if s==0 and 'FABLE_ENGINE' not in x and ev(x,have|set(add)): return None
    return sorted(set(add))
def cc(s,o,a):
    fl=[f for f in ent[a].get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')]
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['nice','-n','19','timeout','90','python3','-I',LT+'/c32x/fx/cc.py',s,o]+fl,capture_output=True,text=True); return r.stdout+r.stderr
def secs(o):
    s,y=DC.read(o); return {(k[1],str(k[2])):(s[i]['raw'],[(r[0],r[2],y[r[1]]['name']) for r in s[i]['rel']]) for k,i in DC._key(s).items()}
P=pickle.load(open(sorted(glob.glob(L+'/r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))[0]
def same(ho,no,a):
    A,B=secs(ho),secs(no); old=P.get(a+'#self') or ''; m=[v for k,v in A.items() if k[0].startswith('.text') and (N(k[1])==N(old) or k[1]==old)]
    if not m: return None
    m=m[0]; return any(k[0].startswith('.text') and v[0]==m[0] and [x[:2] for x in v[1]]==[x[:2] for x in m[1]] for k,v in B.items())
cnt=lambda T:sum(len(t[3]) for t in T)
FROM=None
if sys.argv[2]=='--from': FROM=sys.argv[3]; del sys.argv[2:4]
for a in sys.argv[2:]:
    while subprocess.run(['pgrep','-f',f'^(nice .*)?bash {L}/(tools/preb|r/pt|r/pretest).sh'],capture_output=True).stdout: time.sleep(5)
    t0=time.time(); src=next(iter(glob.glob(f'rebuild/src/compiled/*/*/*_{a}.cpp')),None)
    if not src or a not in ent: print(a,'NOROW'); continue
    txt=open(src,errors='replace').read()
    if re.search(r'#include "\.\./src/',txt): print(a,'THIN'); continue
    ho=f'{OUT}/{a}.h.obj'; cc(src,ho,a)
    if not os.path.exists(ho): print(a,'HEADFAIL'); continue
    T=T0_=tables(ho); cur=txt; tried=set(); best=None; note=''
    if FROM:
        g=f'{FROM}/{a}.cpp'
        if not os.path.exists(g): print(a,'NOTEXT'); continue
        cur=open(g).read(); s=f'{OUT}/{a}.cpp'; no=f'{OUT}/{a}.n.obj'; open(s,'w').write(cur); log=cc(s,no,a)
        if not os.path.exists(no): print(a,'COMPILE',' '.join(re.sub(r'^.*\\\\','',l) for l in log.split('\n') if 'error' in l)[:900],flush=True); continue
        T=tables(no)
        if not same(ho,no,a): print(a,'OWN CHANGED',[(k[1][:70],len(v[0])) for k,v in secs(no).items() if k[0].startswith('.text')][:6],cnt(T0_),'->',cnt(T),flush=True); continue
    loc=set(re.findall(r'^\s*(?:class|struct)\s+(?:__declspec\(\w+\)\s*)?(\w+)\s*(?::[^;{]*)?\{',re.sub(r'//[^\n]*','',txt),re.M))
    for it in range(8):
        have=set(re.findall(r'^\s*#\s*define\s+(\w+)',cur,re.M)); sc=collections.Counter()
        for name,A,c,bad,ren in T:
            for s,g,w in bad:
                q=own.get(g,'')
                if not q: continue
                for x in {tuple(z) for z in (need(y,have) for y in decls(tuple(cls(q))).get(fn(q),[])) if z}: sc[x]+=1
        cand=[x for x,_ in sorted(sc.items(),key=lambda y:(-y[1],len(y[0]))) if x not in tried][:7]
        if not cand: break
        ok=False
        for trial in cand:
            tried.add(trial); new=re.sub(r'(?m)^(?=\s*#\s*(?:define|include)\b)',''.join(f'#define {x}\n' for x in trial),cur,count=1); s=f'{OUT}/{a}.cpp'; open(s,'w').write(new); no=f'{OUT}/{a}.n.obj'; log=cc(s,no,a)
            if not os.path.exists(no): note='COMPILE '+' '.join(l for l in log.split('\n') if 'error' in l)[:160]; continue
            T2=tables(no)
            if not same(ho,no,a): note='OWN CHANGED by '+' '.join(trial); continue
            if cnt(T2)<cnt(T): cur,T,ok=new,T2,True; best=trial; break
        if not ok: break
    s=f'{OUT}/{a}.cpp'
    if cur!=txt: open(s,'w').write(cur)
    elif os.path.exists(s): os.remove(s)
    sw=[x for x in re.findall(r'^#define (\w+)',cur,re.M) if x not in set(re.findall(r'^#define (\w+)',txt,re.M))]
    left=[f"{t[0][:60]} {t[1]:08x} {t[2]}: "+' '.join(f'{s}:{g:08x}:{fn(own.get(g,"?"))}/{fn(w)}' for s,g,w in t[3][:4])+(' ..%d'%len(t[3]) if len(t[3])>4 else '') for t in T if t[3]]
    print(a,'RIGHT' if not cnt(T) else 'OPEN',cnt(T0_),'->',cnt(T),'ren',sum(len(t[4]) for t in T),'local' if any(re.search(r'(^|[@?_7])'+x+'@@',t[0]) for x in loc for t in T if t[3]) else '-','|',' '.join(sw),'|',note,'|',' ; '.join(left)[:700],'%ds'%(time.time()-t0),flush=True)
