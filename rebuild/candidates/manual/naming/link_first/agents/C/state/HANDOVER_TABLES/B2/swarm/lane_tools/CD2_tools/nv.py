# nv.py ROWFILE STAGE|TEXTDIR [edit]: compile each row's text (a) as it is, (b) without `#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE`; own function against (a); copies of the predicate class against Fable.exe's homes
import os,sys,re,glob,subprocess,collections; L=os.environ['L']; W=os.environ['W']; os.chdir(W); sys.path[:0]=[os.environ['LT']+'/naming_batch']
import decl_check as DC, census_pairs as CP
ent=CP.catalog('.'); st=sys.argv[2]; D='#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE\n'
def g(p):
    s,y=DC.read(p); return {k[2]:(bytes(s[i]['raw']).rstrip(b'\x90\xcc'),tuple((o,y[j]['name']) for o,j,t in s[i]['rel'])) for k,i in DC._key(s).items() if isinstance(k[2],str) and k[1].startswith('.text')}
def cc(a,txt,tag):
    c=f'{L}/nv/{a}.{tag}.cpp'; o=c[:-3]+'obj'; open(c,'w',encoding='latin-1').write(txt)
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['nice','-n','10','python3','-I',os.environ['LT']+'/c32x/fx/cc.py',c,o]+(ent[a].get('CompilerFlags') or '').split(),capture_output=True,text=True)
    return g(o) if os.path.exists(o) else (r.stdout+r.stderr)[-300:]
for a in open(sys.argv[1]).read().split():
    s='rebuild/src/compiled/'+ent[a]['Source']; t=open(f'{st}/{s}',encoding='latin-1').read().replace('\r','')
    if D not in t: print(a,'no define'); continue
    x=cc(a,t,'a'); y=cc(a,t.replace(D,''),'b')
    if isinstance(x,str) or isinstance(y,str): print(a,'COMPILE',x if isinstance(x,str) else y); continue
    lf=(re.search(r'// Leaf:\s*(\S+)',t) or ['',''])[1]; f=lambda z:next((v for k,v in z.items() if k==lf),None) or max(z.items(),key=lambda q:len(q[1][0]))[1]
    n=lambda k:'-' if y.get(k) is None else f'{len(y[k][0])}/'+','.join(re.sub(r'@.*','',q) for _,q in y[k][1])
    d=[k[:60] for k in sorted(set(x)|set(y)) if x.get(k)!=y.get(k)]
    print(a,'OWN','EQUAL' if f(x)==f(y) else f'DIFF {len(f(y)[0])}v{len(f(x)[0])}','| G',n('??_GCIsThingAlive@NScript@@UAEPAXI@Z'),'| D',n('??1CIsThingAlive@NScript@@UAE@XZ'),'| changed',d,flush=True)
