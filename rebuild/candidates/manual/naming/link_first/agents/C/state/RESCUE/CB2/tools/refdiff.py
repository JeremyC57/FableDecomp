"""refdiff.py KIT ROW.. : own function of cmp/ROW.head.obj against e/ROW.obj, relocation by relocation: each name that changes -> 'row old new home' (home = the address that Fable.exe has there); HAND0 form"""
import sys,struct,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/%s/'%sys.argv[1]; x=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack_from('<I',x,60)[0]; k=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]; SS=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(k)]
def dw(v):
    r=v-0x400000
    for vs,va,rs,rp in SS:
        if va<=r<va+rs: return struct.unpack_from('<I',x,rp+r-va)[0]
def secs(p):
    d=open(p,'rb').read(); n=struct.unpack_from('<H',d,2)[0]; so,ns,oh=struct.unpack_from('<IIH',d,8); st=so+18*ns; z=[]
    nm=lambda q:q.rstrip(b'\0').decode('latin-1') if q[:4]!=b'\0\0\0\0' else (lambda o:d[o:d.index(b'\0',o)].decode('latin-1'))(st+struct.unpack_from('<I',q,4)[0])
    N={}; i=0; own={}
    while i<ns:
        o=so+18*i; v,s,t,c,a=struct.unpack_from('<IhHBB',d,o+8); N[i]=nm(d[o:o+8])
        if s>0 and t==0x20: own.setdefault(s,N[i])
        i+=1+a
    for j in range(n):
        o=20+oh+40*j; vs,va,rs,rp,pr,pl,nr,nl,fl=struct.unpack_from('<IIIIIIHHI',d,o+8)
        if d[o:o+5]!=b'.text': continue
        b=bytearray(d[rp:rp+rs]); rel=[]
        for e in range(nr):
            r,si,t=struct.unpack_from('<IIH',d,pr+10*e); add=struct.unpack_from('<I',b,r)[0]; b[r:r+4]=b'\0'*4; rel.append((r,N[si],t,add))
        z.append((own.get(j+1),bytes(b),rel))
    return z
for a in sys.argv[2:]:
    A=int(a,16); O,Q=secs(R+'cmp/%s.head.obj'%a),secs(R+'e/%s.obj'%a)
    def fit(z):   # the function whose bytes equal Fable.exe at the row
        for n,b,rel in z:
            r=A-0x400000; m=[q for q in SS if q[1]<=r<q[1]+q[2]][0]; y=bytearray(x[m[3]+r-m[1]:m[3]+r-m[1]+len(b)])
            for q in rel: y[q[0]:q[0]+4]=b'\0'*4
            if bytes(y)==b and len(b)>4: yield n,rel
    f,g=list(fit(O)),list(fit(Q))
    if not f or not g: print('#',a,'no function equal to Fable.exe in','HEAD' if not f else 'the new object'); continue
    (n0,r0),(n1,r1)=f[0],g[0]
    if n0!=n1: print(a,n0,n1,a,sep='\t')
    seen=set()
    for p,q in zip(r0,r1):
        if p[1]!=q[1] and (p[1],q[1]) not in seen:
            seen.add((p[1],q[1])); v=dw(A+p[0]); h=(v+A+p[0]+4)&0xffffffff if p[2]==0x14 else (v-p[3])&0xffffffff
            print(a,p[1],q[1],'%08x'%h,sep='\t') if p[3]==q[3] else print('#',a,'addend differs',p,q)
