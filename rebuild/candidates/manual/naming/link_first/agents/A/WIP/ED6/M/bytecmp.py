"""bytecmp.py LIST DIR : stored object against a fresh one: every section but the debug ones (bytes, flags, relocations by name), and the symbol list"""
import sys,struct,collections
def rd(p):
    b=open(p,'rb').read(); m,ns,t,ps,nn,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nn; sy={}; i=0
    while i<nn:
        o=ps+18*i; x=b[o:o+8]; n=(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1'); v,sc,ty,c,ax=struct.unpack_from('<IhHBB',b,o+8); sy[i]=(n,v,sc,ty,c); i+=1+ax
    L=[]; num={}
    for k in range(1,ns+1):
        q=20+40*(k-1); nm=b[q:q+8]; z,r,rr=struct.unpack_from('<III',b,q+16); nr=struct.unpack_from('<H',b,q+32)[0]
        if nm.startswith((b'.debug',b'.drectve')): continue
        num[k]=len(L); L.append((nm,b[r:r+z] if r else z,struct.unpack_from('<I',b,q+36)[0],[(a,sy[i][0],t) for a,i,t in (struct.unpack_from('<IIH',b,rr+10*j) for j in range(nr))]))
    import re; h=lambda n:re.sub(r'\?A0x[0-9a-f]{8}|\$SG\d+|\$[LT]\d+','#',n)
    return [(a,d,f,[(x,h(y),z) for x,y,z in R]) for a,d,f,R in L],sorted((h(n),v,num.get(sc,sc),ty,c) for n,v,sc,ty,c in sy.values() if (sc<=0 or sc in num) and not n.startswith(('.file','@comp.id')) and not n.startswith('.debug'))
U={l.split('\t')[0]:l.rstrip('\n').split('\t')[2] for l in open('w/M/units.tsv') if '\thave\t' in l}; c=collections.Counter()
import os
for a in open(sys.argv[1]).read().split():
    k='lp5' if '/lp5/' in U[a] else 'used' if '/used/' in U[a] else 'hdobj'; f=sys.argv[2]+'/%s.obj'%a
    if not os.path.exists(f): c[k,'not compiled']+=1; continue
    x,y=rd(U[a]),rd(f); e='equal' if x==y else 'sections equal, symbols differ' if x[0]==y[0] else 'DIFFER'; c[k,e]+=1
    if e!='equal': print(a,k,e,[p for p in zip(*[z[1] for z in (x,y)]) if p[0]!=p[1]][:2])
print(dict(c))
