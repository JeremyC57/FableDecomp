"""strtab.py OBJ [OUT] : the 14 start-up functions and the 14 exit functions of the unit's object against Fable.exe: the bytes, the address of the object, the literal with its length, the exit function that is registered, and the order.
Nothing is taken from the names _$E<n>: the functions are found through the start-up table .CRT$XCU of the object, in its order."""
import sys,struct,os; _a=sys.argv; sys.argv=['x','x','x']; from lib7 import *; sys.argv=_a
Y,sec=parse(_a[1]); AT={}; 
for n,v,s,c,i in Y:
    if s>0: AT[n]=(s,v)
def body(n): s,v=AT[n]; return sec[s][1][v:],[(o-v,t,m) for o,t,m in sec[s][2] if o>=v]
X=[(o,m,s) for s in sec if sec[s][0]=='.CRT$XCU' for o,t,m in sec[s][2]]; X=[m for o,m,s in sorted(X,key=lambda x:(x[2],x[0]))]
i4=lambda va: struct.unpack('<I',rd(va,4))[0]; z=lambda b: b.split(b'\0',1)[0].decode('latin1'); rel=lambda va: (va+5+i4(va+1))&0xffffffff
S=[0x0121a935+29*k for k in range(14)]; bad=0; o=['start-up\texit\tnames in the unit\tname of the object in the unit\tobject in Fable.exe\tliteral in Fable.exe\tits bytes\tliteral in the unit\tits bytes\tlength argument\tstart-up bytes\texit bytes']
print('start-up functions in the unit, in the order of its table:',X)
if len(X)!=14: bad+=1
OBJ={}
for va,n in zip(S,X):
    b,R=body(n); b=b[:29]; r=rd(va,29); q={k:m for k,t,m in R if k<29}; assert sorted(q)==[3,8,13,18,23],q
    lit=i4(va+3); obj=i4(va+8); ex=i4(va+18); e=q[18]; eb,eR=body(e); eb=eb[:10]; er=rd(ex,10); eq={k:m for k,t,m in eR if k<10}
    mask=lambda y,P: bytes(0 if any(p<=k<p+4 for p in P) else c for k,c in enumerate(y)); same=mask(b,q)==mask(r,q)
    L_=AT[q[3]]; lb=sec[L_[0]][1][L_[1]:]; rl=rd(lit,64); u=z(lb); w=z(rl)
    ok=[same, mask(eb,[1,6])==mask(er,[1,6]), u==w, lb[:len(w)+1]==rl[:len(w)+1], b[1]==r[1]==0xff, rel(va+12)==0x0099ebf0 and q[13]=='??0CCharString@@QAE@PBDJ@Z', rel(va+22)==0x004012bc and q[23]=='_atexit', i4(ex+1)==obj, eq[1]==q[8], eq[6]=='??1CCharString@@QAE@XZ' and rel(ex+5)==0x0099eae0]
    if obj in OBJ.values() or q[8] in OBJ: ok.append(False)
    OBJ[q[8]]=obj; bad+=not all(ok)
    o.append('%08x\t%08x\t%s %s\t%s\t%08x\t%s\t%d\t%s\t%d\t%d\t%s\t%s'%(va,ex,n,e,re.sub(r'@\?A0x.*','',q[8]).lstrip('?'),obj,w,len(w)+1,u,len(sec[L_[0]][1]),struct.unpack_from('<b',b,1)[0],'equal' if ok[0] else 'DIFFERENT','equal' if ok[1] else 'DIFFERENT')+('' if all(ok) else '\tFAULT %s'%ok))
# every use of a string in the unit's functions: the instruction's place in Fable.exe holds the address of the same object
U=0; F=funcs(_a[1]); ROW=dict(l.split() for l in open(os.environ['L']+'/kit_C_TRADE_1/leaf.txt'))
for a,n in ROW.items():
    for k,t,m in F[n][2]:
        if m in OBJ:
            U+=1; add=struct.unpack_from('<I',F[n][1],k)[0]
            if i4(int(a,16)+k)!=OBJ[m]+add: bad+=1; o.append('USE FAULT %s+%x %s'%(a,k,m))
o.append('# %d uses of the strings in the 23 functions: each holds in Fable.exe the address of the same object. Faults in all: %d'%(U,bad))
print('\n'.join(o)); 
if len(_a)>2: open(_a[2],'w').write('\n'.join(o)+'\n')
