"""wv.py N : stage $L/w/WV<N> of wave part N: row texts of w/GWH (parts 1-3 without the switch _SETPOINTER_T), tests in which a model named CIntelligentPointer* declares GetPItem / SetPItem itself: Get / SetPointer there and at the calls; the base's member and its stubs keep the name. Writes changed (tests), rows"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *; from gw import mask,block; import shutil
n=int(sys.argv[1]); st=L7+'w/WV%d/'%n; shutil.rmtree(st,ignore_errors=True); os.makedirs(st); R=open(os.environ['KEEP']+'/wave/PART%d.txt'%n).read().split(); G=L7+'w/GWH/'
T={re.findall(r'[0-9a-f]{8}',f)[-1]:f for f in subprocess.check_output(['git','ls-files','rebuild/tests'],cwd=W,text=True).split() if re.findall(r'[0-9a-f]{8}',f)}
def put(p,t): os.makedirs(os.path.dirname(st+p),exist_ok=True); open(st+p,'w',encoding='latin1',newline='').write(t)
CL=re.compile(r'(?:class|struct)\s+(\w+)\s*(?:<[^<>{;]*>)?\s*(?::[^{;]*)?\{')
def test(t):
    k=mask(t); keep=[]; names=set()
    for m in CL.finditer(k):
        e=block(k,m) if ';' in k[k.index('{',m.start()):] else len(k); b=k[m.start():e]
        if re.match(r'CIntelligentPointer\w*$',m[1]):
            if re.search(r'\bGetPItem\s*\(\s*\)\s*const',re.sub(r'::\s*GetPItem','',b)): names.add('GetPItem')
            if re.search(r'\bvoid\s+SetPItem\s*\(',b): names.add('SetPItem')
        else: keep.append((m.start(),e))
    if not names: return t,names
    o=[]; i=0
    for m in re.finditer(r'(CBase\w*\s*::\s*|this->CBase\w*\s*::\s*)?\b(%s)\b'%'|'.join(sorted(names)),k):
        if m[1] or any(a<=m.start()<e and re.search(r'(?:class|struct)\s+CBase',k[a:a+40]) for a,e in keep): continue
        o.append(t[i:m.start(2)]+{'GetPItem':'Get','SetPItem':'SetPointer'}[m[2]]); i=m.end(2)
    return ''.join(o)+t[i:],names
ch=[]; cnt=collections.Counter()
for a in R:
    s='rebuild/src/compiled/'+C()[a]['Source']
    if os.path.exists(G+s):
        t=open(G+s,encoding='latin1',newline='').read()
        if n<4: t=re.sub(r'#define FABLE_RETAIL_CINTELLIGENTPOINTER_SETPOINTER_T[^\n]*\n','',t)
        put(s,t); cnt['texts']+=1
    else: cnt['thin']+=1
    t=open(W+T[a],encoding='latin1',newline='').read(); u,nm=test(t)
    if u!=t: put(T[a],u); ch.append(a); cnt.update(nm)
if n>=4: put('rebuild/include/engine/CIntelligentPointer.h',open(G+'rebuild/include/engine/CIntelligentPointer.h',encoding='latin1',newline='').read())
open(st+'rows','w').write(' '.join(R)); open(st+'changed','w').write(' '.join(ch)); print('part',n,len(R),'rows',dict(cnt),'changed tests',len(ch))
