"""tc.py: trial compile of one row (snapshot source, or a changed text) with the row's own flags; compares every function of the object with the snapshot's object.
use: from tc import trial;  trial(addr, new_text or None, {header: new text})  -> dict(symbol -> 'equal'|'other bytes'|'other names'|'gone'|'new', used flag)"""
import os,sys,subprocess,pickle,hashlib,re
S=os.environ['S'];H=S+'/research/RS4/'; sys.path.insert(0,H+'tools'); import copies2 as K
SN=H+'work/snap'; os.environ.update(WINEPREFIX=S+'/wine/prefix2',WINEARCH='win32',WINEDEBUG='-all',WINEDLLOVERRIDES='mscoree,mshtml=',FABLE_ROOT=SN)
CL=S+'/wine/vc71rtm/bin/cl.exe'; w=lambda p:'Z:'+p.replace('/','\\')
src=pickle.load(open(H+'work/src.pkl','rb')); fl={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(S+'/lanes/LK2/lp4/rows.tsv')}
N=[0]
def text(a): return open(src[a],encoding='utf-8').read()
def vc71(s):
    for e,d in(("&lt;","<"),("&gt;",">"),("&quot;",'"'),("&apos;","'"),("&amp;","&")): s=s.replace(e,d)
    return '\n'.join(l for l in s.replace('__thiscall','__fastcall').splitlines() if 'static_assert' not in l)
def comp(a,t,hdr={},tag='t'):
    d=H+'work/tc/%s_%s'%(a,tag); os.makedirs(d+'/ov',exist_ok=True)
    for h,x in hdr.items(): os.makedirs(os.path.dirname(d+'/ov/'+h) or '.',exist_ok=True); open(d+'/ov/'+h,'w',encoding='utf-8').write(x)
    open(d+'/%s.cpp'%a,'w',encoding='utf-8').write(vc71(t)); o=d+'/%s.obj'%a
    if os.path.exists(o): os.unlink(o)
    e=dict(os.environ,INCLUDE=';'.join(w(x) for x in(S+'/wine/vc71rtm/include',d+'/ov',SN+'/rebuild/include')))
    r=subprocess.run(['nice','wine',CL,'/nologo','/c']+fl[a][3].split()+['/Fo'+w(d)+'\\',w(d+'/%s.cpp'%a)],capture_output=True,text=True,errors='replace',env=e,cwd=d,timeout=300); N[0]+=1
    return o if os.path.exists(o) else (r.stdout+r.stderr)[-1500:]
def funcs(p):
    o=K.Ob(p); R={}
    for sc,v,m in o.syms+[x for x in o.stat if x[2][:3]==b'_$E']:
        if o.sec[sc-1][9]&0x20:
            b,T=o.body(sc,v,o.end(sc,v)); R[K.norm(m).decode('latin1')]=(b.rstrip(b'\x90\xcc'),T)
    return R
def cmpobj(p,q):
    A,B=funcs(p),funcs(q); R={}
    for n in set(A)|set(B): R[n]='gone' if n not in B else 'new' if n not in A else 'equal' if A[n]==B[n] else 'other names' if A[n][0]==B[n][0] else 'other bytes'
    return R
def trial(a,t=None,hdr={},tag='t'):
    o=comp(a,t or text(a),hdr,tag)
    if not o.endswith('.obj') or not os.path.exists(o): return {'ERROR':o}
    return cmpobj(K.D+a+'.obj',o)
def homes(p,names=None):
    """the object's functions against the landed rows' code: {name: equal?}"""
    D,home,_,_=pickle.load(open(H+'work/all.pkl','rb')); F=funcs(p); R={}
    for n in F:
        if n in home and home[n] in D[n]:
            h=D[n][home[n]]; R[n]=F[n][0]==h[0] and tuple(F[n][1])==tuple(h[1])
    return R
