# try.py [ROW..] : every used copy of LEAFHOME_COPIES.tsv (NODUP, same name, no GetSubDef/GetDef): its definition out of the row's text (declared only), and the row's own function against HEAD's object
import re,sys,os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; P=S+'lanes/CB2/r/P148/'; W=S+'wt_coord/'
exec(open(S+'lanes/CB2/tools/plan148.py').read().split("for k,n,pl,r,h,sz,sy in sorted")[0])
src=open(S+'lanes/CB2/r/C_ALIVESLOT_1/reduce.py').read(); ns={}; exec('import sys,re,subprocess,struct,os\n'+src[src.index('def obj'):src.index('def cc')],ns); obj=ns['obj']
def cc(p,o,fl):
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['bash','-c','. %slanes/CB2/e.sh; cd %swt_cb2_h; timeout 200 nice -n 10 python3 -I tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py %s %s %s -I$PWD/rebuild/include -I$PWD/rebuild/src/compiled/%s </dev/null 2>&1'%(S,S,p,o,fl,os.path.dirname(cur))],capture_output=True,text=True)
    return obj(o) if os.path.exists(o) else r.stdout[-400:]
def name(sy):
    m=re.match(r'\?\?1(\w+)',sy)
    if m: return '~'+m[1]
    if sy.startswith('??Y'): return 'operator+='
    if sy.startswith('??A'): return 'operator[]'
    return re.match(r'\?+\$?(\w+)',sy)[1]
def cut(t,sy,get=False,put=None):
    nm=name(sy); out=[]; q=None
    tn={'??$Transfer@M':'<float>','??$Transfer@J':'<long>','??$Transfer@VC3':'<C3DVector>','??$Transfer@VCC':'<CCharString>'}; nm2=nm+next((v for k,v in tn.items() if sy.startswith(k)),'')
    for m in re.finditer(re.escape(nm2)+r'\s*(?:<[^;(){}]*>)?\s*\(',t):
        i=m.end(); d=1
        while d and i<len(t): d+=(t[i]=='(')-(t[i]==')'); i+=1
        mm=re.match(r'(\s|const\b|/\*.*?\*/|//[^\n]*\n|:[^{;]*)*\{',t[i:])
        if not mm: continue
        b=max(t.rfind(';',0,m.start()),t.rfind('}',0,m.start()),t.rfind('\n#',0,m.start()),t.rfind('{',0,m.start()))+1
        if t[b-1]!='\n' and t[b:b+1]=='#' or t[b-1:b+1]=='\n#': b=t.index('\n',b+1)+1
        while re.match(r'\s*(//[^\n]*\n|#[^\n]*\n)',t[b:]): b+=re.match(r'\s*(//[^\n]*\n|#[^\n]*\n)',t[b:]).end()
        sig=t[b:i]+(' const' if re.match(r'\s*const\b',t[i:]) else ''); j=i+mm.end(); d=1
        while d and j<len(t): d+=(t[j]=='{')-(t[j]=='}'); j+=1
        if b>=m.start(): b=t.rfind('\n',0,m.start())+1; sig=t[b:i]+(' const' if re.match(r'\s*const\b',t[i:]) else '')
        if re.search(r'\b(if|for|while|return|class|struct)\b',sig.split('(')[0]): continue
        q=(b,j,sig); break
    if not q: return None
    if get: return t[q[0]:q[1]]
    if put is not None: return t[:q[0]]+'\n'+put+t[q[1]:]
    b,j,sig=q; csig=re.sub(r'//[^\n]*|/\*.*?\*/','',sig,flags=re.S); csig='\n'.join(x for x in csig.split('\n') if x.strip() and not x.startswith('#')); csig=re.sub(r'__declspec\(noinline\)\s*|FABLE_QUADRIC_BOUNDARY\s*','',csig); sp=csig.split('(')[0]
    if re.search(r'::\s*'+re.escape(nm),sp) and 'template' not in sp and not re.search(r'\bN[A-Z]\w+::'+re.escape(nm),sp): new=''   # member: the class declares it
    elif 'NProgressDisplay::' in sp or 'NShape::' in sp: new=''
    else: new=re.sub(r'__declspec\(noinline\)\s*','',csig).strip()+';'
    return t[:b]+'\n'+new+t[j:]
from collections import OrderedDict
G=OrderedDict()
for k,n,pl,r,h,sz,sy in sorted(rows,key=lambda r:r[3]): G.setdefault(r,[]).append((h,sy))

def leafof(r,t):
    m=re.search(r'// Leaf: (\S+)',t)
    for l in open(W+'rebuild/oracles/self_symbols.tsv'):
        if l.startswith(r+'\t'): return l.split('\t')[1]
    return m and m[1]
def sec(o,n): return next((x for x in o if any(q.decode()==n for q,_ in x[3])),None)
import collections
for r in sys.argv[1:] or list(G):
    cur=cat[r][0]; fl='' if cat[r][1]=='-' else cat[r][1]; t,_=text(r); leaf=leafof(r,t); u=t; bad=[]
    open(P+r+'.h.cpp','w',encoding='latin-1').write(t); A=cc(P+r+'.h.cpp',P+r+'.h.obj',fl)
    if isinstance(A,str): print(r,'HEAD text does not compile here',flush=True); continue
    H={}
    for h,sy in G[r]:
        th,_=text(h); ch=cur; cur=cat[h][0]; open(P+h+'.home.cpp','w',encoding='latin-1').write(th); H[h]=cc(P+h+'.home.cpp',P+h+'.home.obj','' if cat[h][1]=='-' else cat[h][1]); cur=ch
        d=cut(th,sy,get=True); v=cut(u,sy,put=d) if d else None
        if v is None: bad.append(h+(' no text of its own' if d else ' home text not found'))
        else: u=v
    if u==t: print(r,'MERGE none',bad,flush=True); continue
    open(P+r+'.m.cpp','w',encoding='latin-1').write(u); B=cc(P+r+'.m.cpp',P+r+'.m.obj',fl)
    if isinstance(B,str): print(r,'MERGE COMPILE',' '.join(h for h,_ in G[r]),B[:260].replace('\n',' '),flush=True); continue
    res=[]
    for h,sy in G[r]:
        x=sec(H[h],sy) if not isinstance(H[h],str) else None; y=sec(B,sy); res.append('%s copy %s'%(h,'= home' if x and y and x[1:3]==y[1:3] else 'missing' if not y else 'home object?' if not x else 'DIFF %d/%d'%(len(x[1]),len(y[1]))))
    x,y=sec(A,leaf),sec(B,leaf); print(r,'MERGE row','EQUAL' if x and y and x[1:3]==y[1:3] else 'DIFF','; '.join(res),bad or '','flags',fl or '-',flush=True)
