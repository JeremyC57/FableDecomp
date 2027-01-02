import sys; O=sys.argv[1]; sys.argv=['x','y']
exec(open('w/M/m1.py').read().split("if __name__=='__main__'")[0])
import glob; o=Obj(O); inv={}
for a,f in BY.items():
    for n in f: inv.setdefault(n,set()).add(a)
for f in o.fn:
    d,R,sc,v=o.code(f); A=sorted(x for x in inv.get(f,()) if x.startswith('00cb')); r=''
    if A:
        x=int(A[0],16); m=bytearray(d); e=bytearray(rd(x,len(d)))
        for off,nm,t in R: m[off:off+4]=b'\0'*4; e[off:off+4]=b'\0'*4
        r='EQUAL' if m==e else 'DIFF %d'%sum(p!=q for p,q in zip(m,e))
    print(A,len(d),r,f[:90])
