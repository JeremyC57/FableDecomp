"""autoshare.py OUTDIR ROW... : for rows with local models of classes whose class tables are wrong and that have a shared header: takes the local models out, puts the header in with the defines
and includes of a landed row that uses it (recipe), adds the switches of missing virtual functions (swfind), compiles; output like swfind.py; texts in OUTDIR/ROW.cpp"""
import sys,os
A=sys.argv; src_=open(os.environ['L']+'/r/swfind.py').read().split("\nFROM=None\n")[0]; exec(src_)
sys.path.insert(0,L+'/r'); import locshare as Q, functools
F={f[-12:-4]:f for f in glob.glob('rebuild/src/compiled/*/*/*.cpp')}
RC=L+'/r/recipes.pkl'
if not os.path.exists(RC):
    U=collections.defaultdict(list)
    for a,f in F.items():
        t=open(f,errors='replace').read(); pre=[]
        for l in t.split('\n'):
            m=re.match(r'\s*#\s*(define|include|undef|pragma|if\w*|else|endif)\b(.*)',l)
            if not m: continue
            if m[1]=='define' and re.match(r'\s*FABLE_RETAIL_\w+\s*(//.*)?$',m[2]): pre.append('#define '+m[2].split('//')[0].strip())
            elif m[1]=='include' and '../src' not in l:
                i=re.sub(r'\s*//.*','',l).strip(); pre.append(i); x=re.match(r'#\s*include "engine/(\w+)\.h"',i)
                if x: U[x[1]].append((len(pre),a,list(pre)))
            elif m[1] not in('define','include','pragma'): break
    pickle.dump({k:sorted(v)[:400] for k,v in U.items()},open(RC,'wb'))
U=pickle.load(open(RC,'rb'))
def hdr(x): return f'rebuild/include/engine/{x}.h'
@functools.lru_cache(None)
def conds_of(x):         # condition stacks of the definitions of class x that have virtual functions
    o=[]; st=[]; cur=None; f=hdr(x)
    t=open(f,errors='replace').read(); L_=t.split('\n')
    for i,l in enumerate(L_):
        s=l.strip(); m=re.match(r'#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)',s)
        if m:
            k,y=m[1],re.sub(r'//.*|/\*.*','',m[2]).strip()
            if k=='ifdef': st.append([(1,f'defined({y})')])
            elif k=='ifndef': st.append([(0,f'defined({y})')])
            elif k=='if': st.append([(1,y)])
            elif k=='elif' and st: st[-1]=[(0,z) for _,z in st[-1]]+[(1,y)]
            elif k=='else' and st: st[-1]=[(0,z) for _,z in st[-1]]
            elif k=='endif' and st: st.pop()
        elif re.match(r'(?:class|struct)\s+(?:FABLE_\w+\s+|__declspec\(\w+\)\s*)?'+x+r'\b[^;]*$',s) and not s.endswith(';'):
            d=0; n=0; j=i; ba=False
            while j<len(L_):
                u=re.sub(r'//.*','',L_[j]); d+=u.count('{')-u.count('}'); n+=len(re.findall(r'\bvirtual\b',u)); ba|='{' in u
                if ba and d<=0: break
                j+=1
            o.append((n+(5 if re.search(x+r'\s*:\s*',l) else 0),[c for lv in st for c in lv]))
    return o
@functools.lru_cache(None)
def closure(i):
    f='rebuild/include/'+i; o=set()
    if not os.path.exists(f): return frozenset()
    seen=set(); q=[f]
    while q:
        g=q.pop()
        if g in seen or not os.path.exists(g): continue
        seen.add(g); t=open(g,errors='replace').read()
        for x in re.findall(r'#\s*include "([^"]+)"',t):
            for h in('rebuild/include/'+x,os.path.dirname(g)+'/'+x): q.append(h)
        o|={n for n,_,_ in Q.blocks(t)}
    return frozenset(o)
def recipes(x):
    o=[]; best=max([n for n,_ in conds_of(x)] or [0])
    for n,a,p in U.get(x,[]):
        have={y.split()[1] for y in p if y.startswith('#define')}
        sc=max([k for k,c in conds_of(x) if all(ev(e,have)==bool(s) or 'FABLE_ENGINE' in e or 'FABLE_RETAIL_HEADER' in e for s,e in c)] or [-1])
        o.append((-sc,n,p))
    r=[]
    for sc,n,p in sorted(o,key=lambda y:y[:2]):
        if p not in r: r.append(p)
        if len(r)==3: break
    if not r:
        c=max(conds_of(x),key=lambda y:y[0])[1] if conds_of(x) else []; r=[['#define '+y for y in (need(c,set()) or [])]+[f'#include "engine/{x}.h"']]
    return r
def offs(body):          # member name by offset from the +0x comments
    o={}
    for l in body.split('\n'):
        m=re.search(r'(\w+)(?:\[[^\]]*\])?\s*;\s*//.*?\+?(0x[0-9a-fA-F]+)',l)
        if m and '(' not in l.split(';')[0]: o.setdefault(int(m[2],16),m[1])
    return o
def build(txt,X,pick,extra,adddef):
    B=Q.blocks(txt); names={n for n,_,_ in B}; pre=[]
    for x in X:
        p=recipes(x); p=p[min(pick,len(p)-1)]
        for l in p:
            if l not in pre: pre.append(l)
    inc=[l for l in pre if l.startswith('#include')]; defs=[l for l in pre if l.startswith('#define')]+['#define '+y for y in adddef]
    cl=set()
    for l in inc:
        m=re.search(r'"([^"]+)"',l)
        if m: cl|=closure(m[1])
    rm=[(a,b,n) for n,a,b in B if n in X or n in extra or n in cl]
    ren={}
    for a,b,n in rm:
        h=hdr(n)
        if os.path.exists(h):
            ho=offs(open(h,errors='replace').read())
            for k,v in offs(txt[a:b]).items():
                if k in ho and ho[k]!=v and re.fullmatch(r'\w+',ho[k]): ren[v]=ho[k]
    keep=txt
    for a,b,n in sorted(rm,reverse=True): keep=keep[:a]+keep[b:]
    gone={n for _,_,n in rm}
    for n,a,b in B:
        if n not in gone and not re.search(r'\b'+n+r'\b',re.sub(r'(?s)(?:class|struct)\s+'+n+r'\b[^;{]*\{.*?\n\};','',re.sub(r'//[^\n]*','',keep))) and any(re.search(r'\b'+n+r'\b',txt[x:y]) for x,y,_ in rm): rm.append((a,b,n)); gone.add(n)
    rm.sort()
    if not rm: return None,None
    o=txt; p0=rm[0][0]
    for a,b,n in reversed(rm): o=o[:a]+('@@PRE@@' if a==p0 else '')+o[b:]
    if 'FileAccessType' in gone: o=o.replace('FILE_ACCESS_WRITE','FILE_ACCESS_CREATE')
    for v,w in ren.items(): o=re.sub(r'(?<=[.>])'+v+r'\b',w,o)
    hi={re.sub(r'\s*//.*','',l).strip() for l in o.split('\n') if l.strip().startswith('#include')}
    o=o.replace('@@PRE@@','\n'.join(l for l in inc if l not in hi)+'\n')
    have=set(re.findall(r'(?m)^\s*#\s*define\s+(\w+)',o)); nd=''.join(l+'\n' for l in defs if l.split()[1] not in have)
    m=re.search(r'(?m)^(?!//)',o); o=o[:m.start()]+nd+o[m.start():]
    return re.sub(r'\n{3,}','\n\n',o),sorted(gone)
def improve(a,cur,T,ho,limit=8):
    tried=set(); no=f'{OUT}/{a}.n.obj'; s=f'{OUT}/{a}.cpp'
    for it in range(limit):
        have=set(re.findall(r'(?m)^\s*#\s*define\s+(\w+)',cur)); sc=collections.Counter()
        for name,A_,c,bad,ren in T:
            for s_,g,w in bad:
                q=own.get(g,'')
                if q:
                    for x in {tuple(z) for z in (need(y,have) for y in decls(tuple(cls(q))).get(fn(q),[])) if z}: sc[x]+=1
        ok=False
        for trial in [x for x,_ in sorted(sc.items(),key=lambda y:(-y[1],len(y[0]))) if x not in tried][:6]:
            tried.add(trial); new=re.sub(r'(?m)^(?=\s*#\s*(?:define|include)\b)',''.join(f'#define {x}\n' for x in trial),cur,count=1); open(s,'w').write(new); cc(s,no,a)
            if not os.path.exists(no): continue
            T2=tables(no)
            if same(ho,no,a) and cnt(T2)<cnt(T): cur,T,ok=new,T2,True; break
        if not ok: break
    return cur,T
def left(T): return ' ; '.join(f"{t[0][:60]} {t[1]:08x} {t[2]}: "+' '.join(f'{s}:{g:08x}:{fn(own.get(g,"?"))}/{fn(w)}' for s,g,w in t[3][:4])+(' ..%d'%len(t[3]) if len(t[3])>4 else '') for t in T if t[3])[:600]
def row(a):
    t0=time.time()
    if a not in F or a not in ent: return 'NOROW'
    txt=open(F[a],errors='replace').read()
    if '../src/' in txt: return 'THIN'
    ho=f'{OUT}/{a}.h.obj'; no=f'{OUT}/{a}.n.obj'; s=f'{OUT}/{a}.cpp'; cc(F[a],ho,a)
    if not os.path.exists(ho): return 'HEADFAIL'
    T0_=tables(ho); names={n for n,_,_ in Q.blocks(txt)}; bad={}
    for t in T0_:
        n=re.sub(r'^\?\?_7(.*?)@@6B.*',r'\1',t[0]).split('@'); 
        n[0]=n[0].replace('?$','')
        if t[3] or t[1] is None: bad[n[0]]='_'.join(reversed(n))
    if not cnt(T0_): return 'ALREADY RIGHT'
    X=[n for n in bad if n in names and os.path.exists(hdr(n))]; noh=[n for n in bad if n not in X]
    if not X:
        cc(F[a],no,a); cur,T=improve(a,txt,T0_,ho); open(s,'w').write(cur)
        if os.path.exists(no): os.remove(no)
        if cnt(T)==cnt(T0_): os.remove(s)
        return f"{'RIGHT' if not cnt(T) else 'OPEN' if cnt(T)<cnt(T0_) else 'NOHDR'} {cnt(T0_)} -> {cnt(T)} no local {' '.join(bad)} | {left(T)}"
    best=None; why=[]
    for sub in ([X,X[:1]] if len(X)>1 else [X]):
        for pick in range(3):
            extra=set(); adddef=[]
            for it in range(6):
                new,gone=build(txt,sub,pick,extra,adddef)
                if new is None: break
                open(s,'w').write(new); log=cc(s,no,a)
                if os.path.exists(no): break
                er=[re.sub(r'Z:\S*\\','',l,flags=re.I) for l in log.split('\n') if 'error' in l]; ch=False
                for l in er:
                    m=re.search(r"C2011: '(?:\w+::)*(\w+)'|C2371: '(\w+)'",l); n=m and (m[1] or m[2])
                    if n and n in names and n not in extra: extra.add(n); ch=True
                    for w,d_ in (('CCharString','FABLE_RETAIL_CCHARSTRING'),('CWideString','FABLE_RETAIL_CWIDESTRING')):
                        if w in l and d_ not in adddef and d_ not in open(s).read(): adddef.append(d_); ch=True
                    if "C2248: 'CDiskFileWin32::Opened'" in l:
                        y=re.sub(r'([.>])Opened\b',r'\1IsOpen()',txt)
                        if y!=txt: txt=y; adddef.append('FABLE_RETAIL_CDISKFILEWIN32_ISOPEN_INLINE'); ch=True
                    if 'C2084' in l and 'operator new(size_t,void' in l:
                        y=re.sub(r'(?m)^[^\n]*operator new\([^)\n]*,\s*void\s*\*[^\n]*\{[^\n]*\}[^\n]*\n','',txt)
                        if y!=txt: txt=y; ch=True
                    m=re.search(r"C2084: function '(\w+)::~\w+",l)
                    if m and os.path.exists(hdr(m[1])):
                        for y in re.findall(r'\bFABLE_RETAIL_\w*DTOR_DECL\w*',open(hdr(m[1]),errors='replace').read()):
                            if y not in adddef: adddef.append(y); ch=True; break
                if not ch: why.append(f'[{pick}] '+' '.join(er[:2])[:260]); break
            if not os.path.exists(no) or new is None: continue
            T=tables(no); sm=same(ho,no,a)
            if not sm: why.append(f'[{pick}] OWN CHANGED {cnt(T0_)}->{cnt(T)}'); os.replace(s,f'{OUT}/{a}.chg.cpp'); continue
            cur,T=improve(a,new,T,ho)
            if best is None or cnt(T)<cnt(best[1]): best=(cur,T,gone)
            if not cnt(T): break
        if best and not cnt(best[1]): break
    for f in(s,no):
        if os.path.exists(f): os.remove(f)
    if not best: return f'FAIL {cnt(T0_)} X={" ".join(X)} | '+' || '.join(why)[:800]+f' {time.time()-t0:.0f}s'
    open(s,'w').write(best[0]); T=best[1]
    return f"{'RIGHT' if not cnt(T) else 'OPEN'} {cnt(T0_)} -> {cnt(T)} ren {sum(len(t[4]) for t in T)} gone {' '.join(best[2])} | {left(T)} {time.time()-t0:.0f}s"
if __name__=='__main__':
    for a in A[2:]:
        while subprocess.run(['pgrep','-f',f'^(nice .*)?bash {L}/(tools/preb|r/pt|r/pretest).sh'],capture_output=True).stdout: time.sleep(5)
        import fcntl; lk=open(os.path.dirname(os.environ['L'])+'/trial.lock','a')      # shared trial lock (main, 02:04), held for one row
        fcntl.flock(lk,fcntl.LOCK_EX)
        try: print(a,row(a),flush=True)
        except Exception as e: print(a,'EXC',type(e).__name__,str(e)[:200],flush=True)
        lk.close()
