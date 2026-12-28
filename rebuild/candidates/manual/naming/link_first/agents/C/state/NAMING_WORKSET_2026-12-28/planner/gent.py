"""gent.py: test sources. A test that links its row must use the decided name; a test with a model of its own only has the old words in stub and comment lines. The words are respelled from the
old and the decided name of the address; proof: the test compiles (/Od /W3), its object asks for no old name, and every undecorated name it asks for exists in the finished object of the row."""
from gen3 import *
OLDN=collections.defaultdict(set)
for n,A in OLD.items():
    for a in A:OLDN[a].add(n)
def top(m):
    """(function word or None, [scope words])"""
    x=toks(m)
    if not x:return (m,[]) if re.fullmatch(r'\w+',m) else None
    fn=None;sc_=[];d=0
    if x[0][0]=='i':fn=x[0][1];x=x[1:]
    elif x[0][1]=='?$' :
        if x[1][0]=='i':fn=x[1][1]
        k=1;dp=1
        while k<len(x) and dp:
            if x[k][1]=='?$' :dp+=1
            elif x[k][0]=='c' and x[k][1]=='@':
                # an '@' ends the template list or a nested name
                dp-=1
            k+=1
        return fn,None
    else:x=x[1:]
    for q in x:
        if q[0]=='i':sc_.append(q[1])
        else:break
    return fn,sc_
WORDOK=re.compile(r'[A-Za-z_]\w{3,}$')
def wmap(A,said=''):
    M={};SW=set(re.findall(r'\w+',said));okw=lambda w:w in SW or re.search(r'_Methods|_Retail|_Native|Native$|_[0-9a-fA-F]{8}',w)
    for a in A:
        if a not in DEC:continue
        n=top(DEC[a])
        if not n:continue
        for o in OLDN.get(a,()):
            q=top(o)
            if not q:continue
            if q[0] and WORDOK.match(q[0]) and q[0]!=n[0] and okw(q[0]):
                w=n[0] or ('DeletingDestructorModel' if DEC[a][:4] in('??_G','??_E') else 'DestructorModel' if DEC[a][:3]=='??1' else None)
                if w:M.setdefault(q[0],w)
            if q[1] and n[1] and q[1][0]!=n[1][0] and WORDOK.match(q[1][0]) and okw(q[1][0]) and not os.path.exists(INC+'engine/%s.h'%q[1][0]):M.setdefault(q[1][0],n[1][0])
            elif q[1]==[] and n[1]:pass
    return M
TS=BD+'best_t.pkl';BT=pickle.load(open(TS,'rb')) if os.path.exists(TS) else {}
def tcomp(J):
    """{key:text} -> {key: set of undefined names / str error}"""
    R={};B=[]
    for a,x in J.items():
        if braces(x):R[a]='braces do not match';continue
        q=lack(x)
        if q:R[a]='missing header '+', '.join(q);continue
        k=('t',a,hashlib.md5((x+HH+''.join(srcfile(p) for p in INCS.findall(x))).encode('utf8','surrogateescape')).hexdigest())
        if k in CA:R[a]=CA[k];continue
        B.append((a,x,k))
    for i in range(0,len(B),24):
        load();P=B[i:i+24];E2=dict(E,MECH_LIMIT='60')
        for a,x,_ in P:
            open(TD+'/%s.cpp'%a,'w',errors='surrogateescape',newline='').write(x)
            if os.path.exists(TD+'/%s.obj'%a):os.remove(TD+'/%s.obj'%a)
        V.cl(['/nologo','/c','/Od','/W3','/Fo'+TD+'/']+[TD+'/%s.cpp'%a for a,_,_ in P],E2)
        for a,x,k in P:
            o=TD+'/%s.obj'%a
            if not os.path.exists(o):
                z=V.cl(['/nologo','/c','/Od','/W3','/Fo'+TD+'/',TD+'/%s.cpp'%a],dict(E,MECH_LIMIT='9'))
            if os.path.exists(o):
                try:s,Y=read(o);R[a]={y[0] for y in Y if y[2]==0 and y[3]==2 and y[1]==0};os.remove(o)
                except Exception as e_:R[a]='object cannot be read'
            else:
                t_=(getattr(z,'stdout','') or '')+(getattr(z,'stderr','') or '');R[a]='no object: '+' // '.join(re.sub(r'^.*[\\/]','',q)[:200] for q in [q for q in t_.split('\n') if 'error' in q][:2])
            CA[k]=R[a];os.path.exists(TD+'/%s.cpp'%a) and os.remove(TD+'/%s.cpp'%a)
        print('tests',min(i+24,len(B)),'of',len(B),time.strftime('%H:%M:%S'),flush=True)
    save();return R
def fine(a,u):
    """None = fine, else what is wrong"""
    if isinstance(u,str):return u
    s=SXF.get(a);r=RS.get(a);have={ge(n) for n in r['syms']} if isinstance(r,dict) else set()
    for n in sorted(u):
        if n in OLD:return 'the test asks for the old name '+n[:140]
        if n in TODAY.get(a,()):continue                                       # today's test asks for it too and today's row does not hold it: the linker finds it elsewhere (weak name of a deleting destructor)
        if n[:4]=='??_G' and n not in have:continue                             # default of a weak ??_E: whether anything calls it only the linker knows (linked() below)
        if n[:1]=='?' and n not in LIBN and ge(n) not in have and n not in have:return 'the test asks for %s, which the object of the row does not have'%n[:140]
    return None
LIBN={'??2@YAPAXI@Z','??3@YAXPAX@Z','??_U@YAPAXI@Z','??_V@YAXPAX@Z','?set_new_handler@@YAP6AXXZP6AXXZ@Z','??_7type_info@@6B@','??3@YAXPAXI@Z'}
LK={};TODAY={}
def linked(a,x,u):
    """a test that calls the object of its row: link both and run it. None = PASS"""
    if isinstance(u,str):return u
    s=RS.get(a);have=set(s['syms']) if isinstance(s,dict) else set();ge_={ge(n) for n in have}
    if not any(n[:4]=='??_G' and ge(n) not in ge_ for n in u) and not any(n[:1] in'?@_' and n not in LIBN and (n in have or ge(n) in ge_) and (n[:1]!='_' or a in n) for n in u):return None
    k=('run',a,hashlib.md5((x+HH+(current(SXF[a])[0] or '')).encode('utf8','surrogateescape')).hexdigest())
    if k not in CA:
        from pathlib import Path
        load();run({a:current(SXF[a])[0]},keep=True,FL={a:current(SXF[a])[2]});o=TD+'/%s.obj'%a;w_=Path(BD+'tw');w_.mkdir(exist_ok=True)
        try:CA[k]=V.behaviour_of(x,a,c[a].get('PassPattern') or a+'_TEST PASS',w_,dict(E,MECH_LIMIT='20'),o)
        except Exception as e_:CA[k]='not run: '+repr(e_)[:100]
        os.path.exists(o) and os.remove(o);[p.unlink() for p in w_.glob('*')]
    LK[a]=CA[k];return None if CA[k]=='PASS' else 'linked with the object of its row: '+CA[k]
def main():
    global RS
    H={f:v for f,v in how().items() if '/tests/' in f and Q.fa(f)};A=sorted({Q.fa(f) for f in H if Q.fa(f) in SXF})
    J={a:current(SXF[a])[0] or Q.wt(SXF[a]) for a in A};RS=run({a:x for a,x in J.items() if x},say='rows of the tests',FL={a:current(SXF[a])[2] for a in A})
    K={};X0={}
    for f in H:
        x=ready(f) or Q.wt(f)
        if x:X0[Q.fa(f)]=x
    F={Q.fa(f):f for f in H};U0=tcomp(X0);X1={};LG={}
    ch=[a for a in X0 if not isinstance(U0.get(a,'?'),str) and str(fine(a,U0[a])).startswith('the test asks for ?') and Q.wt(F[a]) and Q.wt(SXF[a])]
    UT=tcomp({a:Q.wt(F[a]) for a in ch});RT=run({a:Q.wt(SXF[a]) for a in ch},say='rows of today')
    for a in ch:
        if not isinstance(UT.get(a,'?'),str) and isinstance(RT.get(a),dict):
            h_={ge(n) for n in RT[a]['syms']};TODAY[a]={n for n in UT[a] if ge(n) not in h_}
    for a,x in X0.items():
        f=F[a];M=wmap({l[0] for l in H[f]},' '.join(l[2] for l in H[f]));y=x
        if M:y=apply_(x,M,{},None,None,None)
        w=fine(a,U0.get(a,'?'))
        if w and w.startswith('the test asks for') and not isinstance(U0[a],str):
            for n in sorted(U0[a]):
                if a in OLD.get(n,()) and a in DEC:
                    d=diff(n,DEC[a])
                    if d:y=apply_(y,*({k:v for k,v in d[0].items() if k not in M},)+d[1:]) or y
        if y!=x:X1[a]=(y,M)
    U1=tcomp({a:y for a,(y,M) in X1.items()});n=collections.Counter()
    for a,x in X0.items():
        f=F[a];w0=fine(a,U0.get(a,'?'));w1=fine(a,U1[a]) if a in X1 else 'x'
        if w1 is None:w1=linked(a,X1[a][0],U1[a])
        if w1 is not None and w0 is None:w0=linked(a,x,U0.get(a,'?'))
        if w1 is None:
            BT[f]=dict(text=X1[a][0],pre=md(ready(f) or ''),proof='compiles; words respelled: '+', '.join('%s -> %s'%q for q in X1[a][1].items())[:200]);n['respelled']+=1
        elif w0 is None:
            sw=set(re.findall(r'\w+',x));old=[q for q in wmap({l[0] for l in H[f]},' '.join(l[2] for l in H[f])) if q in sw]
            if old:LG[f]='the test compiles and needs no new name, but the respelled text does not: '+str(w1)[:200];n['respelling fails']+=1
            else:BT[f]=dict(text=x,pre=md(ready(f) or ''),proof='compiles as it is, asks for no old name; nothing left to respell');n['nothing to do']+=1
        else:LG[f]=(w1 if a in X1 and w1!='x' else w0)[:260];n['open: '+re.sub(r'\?.*','',LG[f])[:40]]+=1
    pickle.dump(BT,open(TS,'wb'));pickle.dump(LG,open(BD+'log_t.pkl','wb'));save();print(len(H),'test files, run with their row:',collections.Counter(LK.values()),n.most_common(14))
if __name__=='__main__':main()
