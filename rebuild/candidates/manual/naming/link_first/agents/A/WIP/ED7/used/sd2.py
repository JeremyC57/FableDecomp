"""sd2.py LIST OUT OBJ1 [OBJ2] : for each (row, home) pair of LIST measure on the objects of OBJ1 (OBJ2 when missing): symbol, same letters, selections, sizes, equal"""
import sys,os; AA=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ["KEEP"]+"/used"); from sdef import *; A=AA
P={a.strip():i for i,a in enumerate(open(W+'rebuild/oracles/link_order.txt'))}
ob=lambda a: next((d+'/%s.obj'%a for d in A[2:] if os.path.exists(d+'/%s.obj'%a)),None)
out=open(A[1],'w'); seen=set()
for l in open(A[0]):
    a,h=l.split()[:2]
    if (a,h) in seen: continue
    seen.add((a,h)); p,q=ob(a),ob(h); da,dh=defs(p),defs(q) if q else {}; o=Ob(p); oh=Ob(q) if q else None; n=0
    for f,s in da.items():
        if h not in homes(a,f): continue
        n+=1; same=f in dh; hn=[x for x in dh if h in T.get(ah(x),())]; k=ah(f) if ah(f) in o.fn else f
        st,why=compare(o,k,h); cz=len(o.code(k)[0]); hk=next((ah(x) if ah(x) in oh.fn else x for x in hn),None) if oh else None; hz=len(oh.code(hk)[0]) if hk else '-'
        st2=compare(oh,hk,h)[0] if hk else '-'
        out.write('\t'.join(map(str,(a,h,s,dh.get(f,dh.get(hn[0]) if hn else '-'),'same' if same else 'other:'+','.join(hn)[:200],cz,hz,st,st2,P.get(a,-1)+1,P.get(h,-1)+1,f,why[:260])))+'\n')
    if not n: out.write('\t'.join((a,h,'gone at the head'))+'\n')
