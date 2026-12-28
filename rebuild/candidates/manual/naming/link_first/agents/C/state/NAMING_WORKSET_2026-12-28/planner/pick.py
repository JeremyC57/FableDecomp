"""pick.py: tries candidate texts, keeps for every file the one that fulfils most lines of HOW.tsv. State: eng/best.pkl {file: dict(text, pre, origin, res)}; pre = md5 of the ready/ text it stands on"""
from cover import *
import subprocess
BEST=BD+'best.pkl';B_=pickle.load(open(BEST,'rb')) if os.path.exists(BEST) else {}
md=lambda t:hashlib.md5(t.encode('utf8','surrogateescape')).hexdigest()
def ready(f):
    p=ORD+'ready_pre/'+f;p=p if os.path.exists(p) else ORD+'ready/'+f;return Q.rd(p).replace('\r\n','\n') if os.path.exists(p) else None
_mg={}
def current(f):
    """(text, origin list)"""
    b=B_.get(f);r=ready(f)
    if b and r is not None and b['pre']==md(r):return b['text'],b['origin'],b.get('flags')
    if b and r is not None and b.get('pretext') is not None:                       # ready/ has changed since: the script's changes go on top of it when they do not touch the same lines
        if (f,md(r)) not in _mg:
            for n_,x_ in(('a',b['text']),('o',b['pretext']),('b',r)):open(BD+'m_'+n_,'w',errors='surrogateescape',newline='').write(x_)
            z=subprocess.run(['git','merge-file','-p',BD+'m_a',BD+'m_o',BD+'m_b'],capture_output=True);_mg[f,md(r)]=z.stdout.decode('utf8','surrogateescape') if z.returncode==0 else None
        x_=_mg[f,md(r)]
        if x_:return x_,b['origin']+['laid over the changed ready/ text'],b.get('flags')
    return r,[],None
def putsrc():
    syncsrc()
    for f in list(B_):
        if ready(f) is not None and B_[f]['pre']==md(ready(f)):srcfile(f[len('rebuild/'):],B_[f]['text'])
def sc(f,r,H):
    if not isinstance(r,dict) or r['own']!='equal':return -9
    a=Q.fa(f);z=cover(f,r,H);n=sum(k for _,k,_ in z)
    return n-0.02*len(misfit(r))-(3 if a in WKIT else 0.2)*(len(r['wrong']) if a in WKIT else max(0,len(r['wrong'])-WALL.get(a,0)))+(0.5 if a in DEC and good(a,r) else 0)-0.01*len(r['old'])
def improve(CD,H,label,maxr=12):
    """CD {file: [(origin,text)]}; one candidate of each file per round. -> {file: [(origin, score, message)]}"""
    F=[f for f in CD if f in H and Q.fa(f)];cur={f:current(f) for f in F};R0=run({Q.fa(f):cur[f][0] for f in F if cur[f][0] is not None},say=label+' base',FL={Q.fa(f):cur[f][2] for f in F});LOG=collections.defaultdict(list)
    S0={f:sc(f,R0.get(Q.fa(f)),H) for f in F};won=0
    for i in range(maxr):
        J={};FL={}
        for f in F:
            if i<len(CD[f]):
                if all(k for _,k,_ in cover(f,R0.get(Q.fa(f)),H)) and not misfit(R0[Q.fa(f)]):continue
                J[Q.fa(f)]=CD[f][i][1];FL[Q.fa(f)]=CD[f][i][2] if len(CD[f][i])>2 else cur[f][2]
        if not J:break
        R=run(J,say='%s round %d'%(label,i+1),FL=FL)
        for a,r in R.items():
            f=SXF[a];s=sc(f,r,H);LOG[f].append((CD[f][i][0],s,r if isinstance(r,str) else r['own']+' '+str(r['ownname'])[:100]))
            if s>S0[f]+0.005:
                S0[f]=s;R0[a]=r;p=ready(f);B_[f]=dict(text=CD[f][i][1],pre=md(p) if p is not None else '',origin=cur[f][1]+[CD[f][i][0]],res=r,flags=FL[a]);won+=1;srcfile(f[len('rebuild/'):],CD[f][i][1])
        pickle.dump(B_,open(BEST+'.n','wb'));os.replace(BEST+'.n',BEST)
    print('%s: %d files tried, %d improved'%(label,len(F),len({f for f in F if f in B_ and B_[f]['origin']!=cur[f][1]})),flush=True)
    return LOG
def tally(H):
    """state of all files: lines fulfilled now"""
    F=[f for f in H if '/src/' in f and Q.fa(f)];J={Q.fa(f):current(f)[0] for f in F if current(f)[0] is not None};R=run(J,say=None,FL={Q.fa(f):current(f)[2] for f in F});n=collections.Counter();full=0
    for f in F:
        z=cover(f,R.get(Q.fa(f)),H);full+=all(k for _,k,_ in z)
        for l,k,p in z:n[k]+=1
    print('source files %d, all lines fulfilled %d; lines fulfilled %d, open %d'%(len(F),full,n[True],n[False]),flush=True);return R
