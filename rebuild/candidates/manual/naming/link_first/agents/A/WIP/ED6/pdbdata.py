"""pdbdata.py ego_r|fablewin VA [n] : disassembles the function at VA of that exe (follows a jmp thunk) and names each absolute data address with the PDB's data records and publics (raw search for offset+section). Reads only."""
import sys,os,struct
from capstone import *
S=os.environ['S']; w=sys.argv[1]; va=int(sys.argv[2],16); n=int(sys.argv[3]) if len(sys.argv)>3 else 200
D=S+'/pdb/debug tlc/'; X,P=(D+'ego_r.exe',D+'Ego_r.pdb') if w=='ego_r' else (D+'FableWin.exe',D+'FableWin.pdb')
E=open(X,'rb').read(); G=open(P,'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; base=struct.unpack_from('<I',E,pe+24+28)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SC=[(E[so+40*i:so+40*i+8].rstrip(b'\0').decode(),)+struct.unpack_from('<IIII',E,so+40*i+8) for i in range(ns)]
def sec(v):
    for i,(m,vs,rva,rs,rp) in enumerate(SC):
        if 0<=v-base-rva<max(vs,rs): return i+1,v-base-rva,rp+v-base-rva if v-base-rva<rs else None,m
def names(v):
    q=sec(v)
    if not q: return []
    k=struct.pack('<IH',q[1],q[0]); o=G.find(k); r=set()
    while o>=0:
        t=struct.unpack_from('<H',G,o-6)[0]
        if t in(0x1007,0x1008,0x1009,0x110c,0x110d,0x110e,0x1107,0x1020):
            z=G[o+6:o+260]; s=z[1:1+z[0]] if t<0x1100 else z.split(b'\0')[0]; r.add('%x:%s'%(t,s.decode('latin1')))
        o=G.find(k,o+1)
    return sorted(r)
if __name__=='__main__':
    md=Cs(CS_ARCH_X86,CS_MODE_32); md.detail=True
    f=sec(va)[2]
    if E[f]==0xe9: va=va+5+struct.unpack_from('<i',E,f+1)[0]; f=sec(va)[2]; print('thunk to %08x'%va)
    c={}
    for i in md.disasm(E[f:f+4000],va):
        n-=1; x=''
        for o in i.operands:
            v=o.mem.disp&0xffffffff if o.type==CS_OP_MEM else o.imm&0xffffffff if o.type==CS_OP_IMM else 0
            q=sec(v) if v>base+0x1000 else None
            if q and q[3]!='.text' and i.mnemonic!='call':
                if v not in c: c[v]=names(v)
                d=q[2]; x+=' ; %08x %s =%s %s'%(v,q[3],E[d:d+4].hex() if d else 'bss',c[v])
        if x: print('%08x %s %s%s'%(i.address,i.mnemonic,i.op_str,x))
        if i.mnemonic=='ret' or n<1: break
