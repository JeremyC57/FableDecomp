"""dis.py ROW..: the row's own function, short, with relocation names; then the outside names"""
import sys,re,struct
from capstone import *
import gens
B='obj/n/'; md=Cs(CS_ARCH_X86,CS_MODE_32)
def sh(n): 
    d=gens.undname([n]).get(n,n); d=re.sub(r'(public|private|protected): |__thiscall |class |struct |enum |__fastcall ','',d); return d[:150]
for r in sys.argv[1:]:
    b=open(B+r+'.obj','rb').read(); m,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*ns; i=0; SY={}
    while i<ns:
        x=b[sp+18*i:sp+18*i+18]; nm=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1'); v,s,t,c,a=struct.unpack_from('<IhHBB',x,8); SY[i]=(nm,v,s,c); i+=1+a
    me=gens.NM[r]; 
    if '?A0x' in me: me=[q[0] for q in SY.values() if q[0].split('?A0x')[0]==me.split('?A0x')[0]][0]
    v,s=[(q[1],q[2]) for q in SY.values() if q[0]==me and q[2]>0][0]
    sz,ro,rp,lp,nr=struct.unpack_from('<IIIIH',b,20+oh+40*(s-1)+16); R={struct.unpack_from('<I',b,rp+10*k)[0]-v:SY[struct.unpack_from('<I',b,rp+10*k+4)[0]][0] for k in range(nr)}
    print('##',r,sz-v); ex=[]
    for z in md.disasm(b[ro+v:ro+sz],0):
        n=[R[k] for k in range(z.address,z.address+z.size) if k in R]
        if n: ex.append(n[0])
        print('%x %s %s%s'%(z.address,z.mnemonic,z.op_str.replace('dword ptr ','').replace('byte ptr','b'),' <'+(sh(n[0])[:70] if n[0] not in ex[:-1] else n[0][:22])+'>' if n else ''),end='; ')
    print()
