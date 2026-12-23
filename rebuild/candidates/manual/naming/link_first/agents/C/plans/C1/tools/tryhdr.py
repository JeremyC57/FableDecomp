"""tryhdr.py VARIANT OVERLAYDIR ADDR...: compile each row at head and with the header overlay; report per row: own function same?, every function whose text changed, and the verdict of each landed-homed function against its home, before and after."""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *
def leaf(a):
    m=re.search(r'^//\s*Leaf:\s*(\S+)',source(a),re.M); return m[1] if m else ''
def report(v,ov,A,H,srcf=None):
    out=[]
    for a in A:
        r=build(a) or build(a,v,src=srcf(a) if srcf else None,overlay=ov)
        if r: out.append((a,'FAIL',r[-300:])); continue
        f,g=funcs(opath(a)),funcs(opath(a,v)); l=leaf(a)
        own='own ?' if l not in f else 'own gone' if l not in g else 'own '+verdict(f[l],g[l])
        L=[]
        for m in sorted(set(f)|set(g)):
            if m in f and m in g and verdict(f[m],g[m])=='EQ': continue
            h=H.get(m); x=lambda q: ('-' if m not in q else str(q[m].n)+('/'+verdict(q[m],funcs(opath(h))[m]) if h and os.path.exists(opath(h)) and m in funcs(opath(h)) else ''))
            L.append((x(f),x(g),m))
        out.append((a,own,L))
    return out
if __name__=='__main__':
    H={r[1]:r[2] for r in rows()}
    for a,o,L in report(sys.argv[1],sys.argv[2],sys.argv[3:],H):
        print(a,o); 
        if isinstance(L,str): print(L); continue
        for x in L: print('    %-10s -> %-10s %s'%(x[0],x[1],x[2][:110]))
