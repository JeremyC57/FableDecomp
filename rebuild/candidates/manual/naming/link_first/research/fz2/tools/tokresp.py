import sys,os,re,json,pickle,subprocess,collections
HERE=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,HERE)
import coff, tinst
from tinst import V,S,ROOT,rec,flags_of
d=json.load(open(S+'/fz2/work/targets.json'))
def parts(s):
    m=re.match(r'^(\?\?_[A-Z]|\?\?[0-9A-Z]|\?)([A-Za-z_]\w*(?:@[A-Za-z_]\w*)*)@@(.*)$',s)
    return (m.group(1),m.group(2).split('@'),m.group(3)) if m and '?$' not in m.group(2) else None
def tailnames(t): return re.findall(r'[A-Za-z_]\w*(?=@)',t)
work=S+'/fz2/tok_work'; os.makedirs(work,exist_ok=True)
res=collections.Counter()
for x in d:
    if x['bucket']!='U' or x['inflight'] or x['thin']: continue
    Xs=sorted(set(e['sym'] for e in x['b'] if not e['same']))
    if len(Xs)!=1: continue
    X=Xs[0]; Sf=x['self']; ps,px=parts(Sf),parts(X)
    if not ps or not px or ps[0]!=px[0] or len(ps[1])!=len(px[1]): continue
    pairs=set((o,n) for o,n in zip(ps[1],px[1]) if o!=n)
    if ps[2]!=px[2]:
        a,b=tailnames(ps[2]),tailnames(px[2])
        if re.sub(r'[A-Za-z_]\w*@','N@',ps[2])!=re.sub(r'[A-Za-z_]\w*@','N@',px[2]) or len(a)!=len(b): continue
        pairs|=set((o,n) for o,n in zip(a,b) if o!=n)
    if len({o for o,_ in pairs})!=len(pairs): res['one_token_two_names']+=1; continue
    T=x['addr']; src=open(ROOT+'/rebuild/src/compiled/'+rec[T]['src'],errors='replace').read()
    new=src
    for o,n in pairs: new=re.sub(r'\b'+re.escape(o)+r'\b','\x00'+n+'\x00',new)
    new=new.replace('\x00','')
    want,flags=flags_of(T); V.use_toolset(want); e=V.toolset_env(V.env())
    sp=f'{work}/{T}.cpp'; open(sp,'w').write(V.vc71(new)); ob=f'{work}/{T}.obj'
    if os.path.exists(ob): os.unlink(ob)
    try: r=subprocess.run(([V.WINE] if V.WINE else [])+[str(V.CL_EXE)]+V.tool_args(['/nologo','/c']+flags+['/Fo'+ob,sp]),capture_output=True,text=True,errors='replace',env=e,timeout=120)
    except subprocess.TimeoutExpired: res['timeout']+=1; continue
    V.use_toolset('')
    if not os.path.exists(ob): res['SRC_FAIL']+=1; print(T,'SRC_FAIL',[l for l in r.stdout.splitlines() if 'error' in l][:1]); continue
    o=coff.Obj(ob); f=o.func(X); h=coff.Obj(S+'/fz2/probe/obj/'+T+'.obj').func(Sf)
    if not f: res['X_not_emitted']+=1; print(T,'NOT_EMITTED',X[:80]); continue
    if f[1]==h[1] and [(a,b) for a,b,_ in f[2]]==[(a,b) for a,b,_ in h[2]]: res['PASS_bytes_equal']+=1
    else: res['object_differs']+=1
print(dict(res))
