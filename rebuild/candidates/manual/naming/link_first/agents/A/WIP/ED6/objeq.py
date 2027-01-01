"""objeq.py DIR1 DIR2 [-v]: the objects of DIR1/rows in both folders: every section outside .debug with its relocation names (hash of an unnamed namespace left out)"""
import sys,os,re; sys.path.insert(0,os.environ['S']+'/keep/ED6/U3/tests'); import struct
def ob(p):
    b=open(p,'rb').read(); m,ns,t,ps,nn,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nn; sy={}; i=0
    while i<nn:
        o=ps+18*i; x=b[o:o+8]; n=(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1'); v,sc,ty,c,ax=struct.unpack_from('<IhHBB',b,o+8); sy[i]=(re.sub(r'\?A0x\w{8}','?A0x',n),v,sc,c); i+=1+ax
    R=[]; nm={}
    for s in sy.values():
        if s[2]>0 and s[3] in(2,3) and s[0][0]!='.': nm.setdefault(s[2],[]).append((s[1],s[0],s[3]))
    for k in range(1,ns+1):
        q=20+40*(k-1); z,r,rr=struct.unpack_from('<III',b,q+16); nr=struct.unpack_from('<H',b,q+32)[0]; n=b[q:q+8].rstrip(b'\0').decode('latin1')
        if n.startswith(('.debug','.drectve')): continue
        R.append((n,sorted(nm.get(k,[])),struct.unpack_from('<I',b,q+36)[0],b[r:r+z] if r else z,[(a,sy[i][0],t) for a,i,t in (struct.unpack_from('<IIH',b,rr+10*j) for j in range(nr))]))
    return sorted(R,key=str),sorted(s[0] for s in sy.values() if s[2]==0)
a,c=sys.argv[1:3]; rows=open(a+'/rows').read().split(); eq=0
for r in rows:
    p=[x+'/on/obj/%s.obj'%r for x in(a,c)]
    if not all(map(os.path.exists,p)): print(r,'no object',[os.path.exists(x) for x in p]); continue
    x,y=ob(p[0]),ob(p[1])
    if x==y: eq+=1
    else: print(r,'DIFFERS: sections only in 1:',[(s[0],[n[1] for n in s[1]][:2],len(s[3]) if isinstance(s[3],bytes) else s[3]) for s in x[0] if s not in y[0]][:5],'only in 2:',[(s[0],[n[1] for n in s[1]][:2],len(s[3]) if isinstance(s[3],bytes) else s[3]) for s in y[0] if s not in x[0]][:5],'open names',sorted(set(x[1])^set(y[1]))[:4])
print('equal',eq,'of',len(rows))
