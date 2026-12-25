import sys,os,struct; sys.path.insert(0,os.environ['L']+'/t')
from capstone import *
a=sys.argv[1]; leaf=sys.argv[2]; b=open(os.environ['L']+'/v12/sm/obj/%s.obj'%a,'rb').read()
n=struct.unpack('<H',b[2:4])[0]; ps,ns=struct.unpack('<II',b[8:16]); st=ps+18*ns
def nm(o):
    r=b[o:o+8]
    if r[:4]==b'\0'*4: i=struct.unpack('<I',r[4:])[0]; return b[st+i:b.index(b'\0',st+i)].decode()
    return r.rstrip(b'\0').decode()
S=[]; i=0
while i<ns:
    o=ps+18*i; S.append((nm(o),*struct.unpack('<IhHBB',b[o+8:o+18]))); 
    for _ in range(b[o+17]): S.append(None)
    i+=1+b[o+17]
s=[x for x in S if x and x[0]==leaf][0]; h=20+40*(s[2]-1); sz,ptr,rp,_,nr=struct.unpack('<IIIIH',b[h+16:h+34]); code=b[ptr:ptr+sz]
R={}
for k in range(nr): v,si,t=struct.unpack('<IIH',b[rp+10*k:rp+10*k+10]); R[v]=S[si][0]
exe=open(os.environ['FABLE_EXE'],'rb').read(); A=int(a,16)
pe=struct.unpack('<I',exe[60:64])[0]; q=pe+24+struct.unpack('<H',exe[pe+20:pe+22])[0]
for k in range(struct.unpack('<H',exe[pe+6:pe+8])[0]):
    vs,va,rs,rp2=struct.unpack('<IIII',exe[q+40*k+8:q+40*k+24])
    if va<=A-0x400000<va+vs: off=A-0x400000-va+rp2
m=Cs(CS_ARCH_X86,CS_MODE_32)
def d(c,rel):
    r=[]
    for x in m.disasm(c,A): r.append((x.address-A,x.mnemonic+' '+x.op_str,next((R[v] for v in range(x.address-A,x.address-A+x.size) if rel and v in R),'')))
    return r
x=d(exe[off:off+sz],0); y=d(code,1)
import difflib
for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,[p[1] for p in x],[p[1] for p in y],False).get_opcodes():
    if t=='equal': continue
    if t=='replace' and all(p[2] for p in y[j1:j2]) and i2-i1==j2-j1: continue
    for p in x[i1:i2]: print('  R %x %s'%(p[0],p[1]))
    for p in y[j1:j2]: print('  O %x %s %s'%p)
    print()
