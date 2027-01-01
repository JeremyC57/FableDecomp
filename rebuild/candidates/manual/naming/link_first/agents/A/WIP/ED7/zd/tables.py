"""tables.py OBJ OUT : every data table of the unit against Fable.exe, pointers followed to their own table; address of each from the references of the functions"""
import sys,os,struct; K=os.path.dirname(os.path.abspath(__file__)); A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
E=open(os.environ['FABLE_EXE'],'rb').read(); e=struct.unpack_from('<I',E,60)[0]; o=struct.unpack_from('<H',E,e+20)[0]
def rd(va,n):
    for k in range(struct.unpack_from('<H',E,e+6)[0]):
        vs,a,rs,ro=struct.unpack_from('<IIII',E,e+24+o+40*k+8)
        if a<=va-0x400000<a+rs: p=ro+va-0x400000-a; return E[p:p+n]
b=open(A[0],'rb').read(); ns,_,sp,nsy=struct.unpack_from('<HIII',b,2); st=sp+18*nsy; S={}; i=0
nm=lambda r: b[r:r+8].rstrip(b'\0').decode() if b[r:r+4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',b,r+4)[0]:].split(b'\0',1)[0].decode()
while i<nsy: r=sp+18*i; v,s,t,c,a=struct.unpack_from('<IhHBB',b,r+8); S[i]=(nm(r),v,s,c,t); i+=1+a
H=lambda s:20+40*(s-1)
def rels(s):
    h=H(s); rp,rr=struct.unpack_from('<II',b,h+20); nr=struct.unpack_from('<H',b,h+32)[0]
    for k in range(nr): va,si,ty=struct.unpack_from('<IIH',b,rr+10*k); yield va,S[si],ty,struct.unpack_from('<I',b,rp+va)[0]
fn={}
for a in open(K+'/rows').read().split():
    l=re.search(r'^// Leaf: (\S+)',open(W+'rebuild/src/compiled/'+C()[a]['Source'],encoding='utf-8',errors='replace').read(),re.M).group(1); fn[l]=int(a,16)
isd=lambda q: q[2]>0 and not struct.unpack_from('<I',b,H(q[2])+36)[0]&0x20
AD={}
for q in S.values():
    if q[0] in fn and q[2]>0 and q[4]==0x20:
        for va,t,ty,add in rels(q[2]):
            if ty==6 and isd(t) and t[0][:1]=='_': AD.setdefault(t[0],set()).add((struct.unpack('<I',rd(fn[q[0]]+va,4))[0]-add)&0xffffffff)
sym={q[0]:q for q in S.values() if isd(q) and q[0][:1]=='_' }
ch=True
while ch:   # the three descriptors hold pointers to the other tables
    ch=False
    for n in list(AD):
        q=sym[n]; base=min(AD[n])
        ends=[x[1] for x in sym.values() if x[2]==q[2] and x[1]>q[1]]+[struct.unpack_from('<I',b,H(q[2])+16)[0]]; end=min(ends)
        for va,t,ty,add in rels(q[2]):
            if q[1]<=va<end:
                if t[0] not in sym: continue
                x=(struct.unpack('<I',rd(base+va-q[1],4))[0]-add)&0xffffffff
                if x not in AD.setdefault(t[0],set()): AD[t[0]].add(x); ch=True
O=[]; bad=0
for n,q in sorted(sym.items(),key=lambda z:min(AD.get(z[0],{0}))):
    if n not in AD: O.append('%s\t-\t-\tnot referred to by the functions of the unit'%n); continue
    ends=[x[1] for x in sym.values() if x[2]==q[2] and x[1]>q[1]]+[struct.unpack_from('<I',b,H(q[2])+16)[0]]; n_=min(ends)-q[1]; rp=struct.unpack_from('<I',b,H(q[2])+20)[0]; x=bytearray(b[rp+q[1]:rp+q[1]+n_]) if rp else bytearray(n_); va=min(AD[n]); y=bytearray(rd(va,n_)); p=0
    for v,t,ty,add in rels(q[2]):
        if q[1]<=v<q[1]+n_: x[v-q[1]:v-q[1]+4]=y[v-q[1]:v-q[1]+4]=b'\0'*4; p+=1
    ok=x==y and len(AD[n])==1; bad+=not ok; O.append('%s\t%s\t%d\t%s%s'%(n,','.join('0x%08X'%z for z in sorted(AD[n])),n_,'equal' if ok else 'DIFFERENT',', %d pointers to the tables named here'%p if p else ''))
open(A[1],'w').write('table\taddress in Fable.exe\tbytes\tvalues\n'+'\n'.join(O)+'\n'); print('\n'.join(O)); print('bad',bad)
