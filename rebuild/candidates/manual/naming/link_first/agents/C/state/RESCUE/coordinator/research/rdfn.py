import sys,struct
from capstone import *
d=open(sys.argv[1],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; o=struct.unpack_from('<H',d,pe+20)[0]
va,rs,ro=struct.unpack_from('<III',d,pe+24+o+12); m=Cs(CS_ARCH_X86,CS_MODE_32)
for q in sys.argv[2:]:
    a,n=q.split(':'); a=int(a,16); n=int(n); b=ro+a-0x400000-va; print('==',q); ins=list(m.disasm(d[b:b+n],a))
    for i in ins:
        if i.mnemonic=='call' or 'ptr' in i.op_str and '0x12' in i.op_str or i.mnemonic in('ret','jmp') : print(hex(i.address),i.mnemonic,i.op_str)
    print('  first:',' ; '.join(i.mnemonic+' '+i.op_str for i in ins[:7]))
t=d.count(struct.pack('<I',0x12a5d94)); print('refs to 012a5d94 in file',t)
i=-1
while (i:=d.find(struct.pack('<I',0x12a5d94),i+1))>=0: print('  at',hex(i-ro+va+0x400000))
