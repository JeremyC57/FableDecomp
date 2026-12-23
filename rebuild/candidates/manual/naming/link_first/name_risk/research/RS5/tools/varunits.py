"""varunits.py: for each split variable: which row can own the unit (its object, compiled as the source is now, already holds the other rows' functions,
equal to retail at their addresses). Compiles the current source of W when it is newer than the snapshot."""
import sys; sys.argv=sys.argv[:1]
import pickle
import ccrow, copies
from ccrow import *
import re
from varusers import V,U
P=ME+'/work/varunits.pkl'
R=pickle.load(open(P,'rb')) if os.path.exists(P) else {}
def incl(a):
    t=open(src[a],errors='replace').read(); m=re.search(r'#include "\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',t); return m.group(1) if m else None
def statics(o): return [n for n,sec,val,scl,isf in o.syms.values() if sec>0 and scl==3 and re.match(r'_\$E\d+$',n)]
def find(o,a):
    """the static function of o that is retail's function at a"""
    copies._o['u']=o; r=[]
    for n in statics(o):
        x=copies.cmp('u',n,int(a,16))[0]
        if x=='equal' or x.startswith('callee'): r.append((n,x))
    return r
if __name__=='__main__':
    import time; t0=time.time()
    for v in V:
        if v[0] in R: continue
        if time.time()-t0>95: print('more'); break
        al=[x for x in re.split('[ ,]+',v[3]) if x]
        al=[x for x in al if x in src]
        res={}
        for a in al:
            t=open(src[a],encoding='utf-8',errors='surrogateescape').read()
            if incl(a): res[a]=('thin',incl(a)); continue
            o,e=compile(a,t,'unit')
            if not o: res[a]=('nocompile',str(e)[:100]); continue
            copies._o['u']=o; own=copies.cmp('u',selfn[a],int(a,16))[0]
            res[a]=('own '+own,{b:find(o,b) for b in al if b!=a and b.startswith('012')},[n for n,sec,val,scl,isf in o.syms.values() if sec!=0 and scl in(2,3) and re.search(re.escape(re.sub(r'\?A0x\w+','',v[2].split('@')[0].lstrip('?_'))),n)][:3])
        R[v[0]]=res
    pickle.dump(R,open(P,'wb'))
    for v in V:
        if v[0] in R: print(v[0],v[2][:40],'users',U[v[0]][:6]); [print('     ',a,x) for a,x in R[v[0]].items()]
