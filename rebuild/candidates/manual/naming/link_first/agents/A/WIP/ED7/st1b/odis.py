# dis.py OBJ SUBSTRING : disassembly of one function of a trial object
import sys; sys.path.insert(0,'/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED7/used')
import struct, capstone
d=open(sys.argv[1],'rb').read(); ns,=struct.unpack_from('<H',d,2); so,nsym=struct.unpack_from('<II',d,8); st=so+18*nsym
def nm(i):
    b=d[so+18*i:so+18*i+8]
    if b[:4]==b'\0\0\0\0': o,=struct.unpack_from('<I',b,4); return d[st+o:d.index(b'\0',st+o)].decode()
    return b.rstrip(b'\0').decode()
i=0
while i<nsym:
    v,sec,ty,cl,na=struct.unpack_from('<IhHBB',d,so+18*i+8)
    if sec>0 and ty==0x20 and sys.argv[2] in nm(i):
        h=20+40*(sec-1); sz,ptr,rp=struct.unpack_from('<III',d,h+16); nr,=struct.unpack_from('<H',d,h+32); R={}
        for k in range(nr): a,s,t=struct.unpack_from('<IIH',d,rp+10*k); R[a]=nm(s)
        print('##',nm(i))
        for x in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32).disasm(d[ptr+v:ptr+sz],0):
            t=[R[a] for a in R if x.address<=a-v<x.address+x.size]; print('  %x %s %s %s'%(x.address,x.mnemonic,x.op_str,(t or [''])[0][:90]))
    i+=1+na
