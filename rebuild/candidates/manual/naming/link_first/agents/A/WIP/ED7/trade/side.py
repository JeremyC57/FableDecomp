"""side.py OBJ ADDR [n] : disassembly of Fable.exe and the object side by side from the first differing instruction"""
import sys; A=sys.argv[:]; sys.argv=['x','x','x']; import copies7 as K; from lib7 import *; import capstone
P,a,n=A[1],A[2],int(A[3]) if len(A)>3 else 14; F=funcs(P); nm=[x for x in F if a in K.B.get(x,())][0]; b=bytearray(F[nm][1]); va=int(a,16); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
R={o:m for o,t,m in F[nm][2]}; X=rd(va,len(b)+40)
def dis(c): return [(i.address,i.size,i.mnemonic+' '+i.op_str) for i in md.disasm(bytes(c),0)]
x,y=dis(X),dis(b)
def nz(s): return re.sub(r'0x[0-9a-f]{5,}|(?<=^call )\S+|(?<=^j.. )\S+|(?<=^j. )\S+|(?<=^jmp )\S+','@',s)
import difflib
s=difflib.SequenceMatcher(None,[nz(q[2]) for q in x],[nz(q[2]) for q in y],False); k=0
for t,i1,i2,j1,j2 in s.get_opcodes():
    if t=='equal': continue
    k+=1
    if k>n: break
    print('--',t,'retail %08x'%(va+x[i1][0]) if i1<len(x) else '', 'obj %x'%(y[j1][0]) if j1<len(y) else '')
    for q in x[max(i1-1,0):min(i2,i1+8)]: print('   R',q[2])
    for q in y[max(j1-1,0):min(j2,j1+8)]: print('   O',q[2],next((R[o][:60] for o in range(q[0],q[0]+q[1]) if o in R),''))
print('hunks',sum(1 for o in s.get_opcodes() if o[0]!='equal'),'ratio %.3f'%s.ratio())
