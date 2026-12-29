"""prefix.py EXE OBJ : home 0x00429950 against the copy of ??M?$CBasicString@D@@QBE_NABV0@@Z in OBJ, on real texts (equal beginnings included).
The copy's one call is linked to Compare 0x00411570 of Fable.exe. Prints runs, blocks of the home reached, and differing results; then the same with mistakes in the copy."""
import struct,sys
from unicorn import *; from unicorn.x86_const import *
import capstone
exe=open(sys.argv[1],'rb').read(); d=open(sys.argv[2],'rb').read(); SYM='??M?$CBasicString@D@@QBE_NABV0@@Z'; HOME=0x429950; CMP=0x411570; AT=0x3000000
pe=struct.unpack_from('<I',exe,60)[0]; so=pe+24+struct.unpack_from('<H',exe,pe+20)[0]
SEC=[struct.unpack_from('<IIII',exe,so+40*i+8) for i in range(struct.unpack_from('<H',exe,pe+6)[0])]
_,ns,_,sp,n,op,_=struct.unpack_from('<HHIIIHH',d,0); st=sp+18*n
def nm(o):
    r=d[o:o+8]; return (d[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0] if r[:4]==b'\0\0\0\0' else r.rstrip(b'\0')).decode('latin1')
k=[i for i in range(n) if nm(sp+18*i)==SYM and struct.unpack_from('<h',d,sp+18*i+12)[0]>0][0]; sc=struct.unpack_from('<h',d,sp+18*k+12)[0]
h=struct.unpack_from('<8sIIIIIIHHI',d,20+op+40*(sc-1)); code=bytearray(d[h[4]:h[4]+h[3]]); calls=[]
for r in range(h[7]):
    va,si,ty=struct.unpack_from('<IIH',d,h[5]+10*r); calls.append((va,nm(sp+18*si),ty)); assert ty==20,calls
    struct.pack_into('<i',code,va,CMP-(AT+va+4))
print('copy',len(code),'bytes; calls',calls); assert len(calls)==1
cs=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
for i in cs.disasm(bytes(code),AT): print('  +%02x %s %s'%(i.address-AT,i.mnemonic,i.op_str))
W=[b'',b'a',b'b',b'ab',b'ac',b'abc',b'abd',b'abcd',b'abca',b'\x80',b'a\x80',b'a\x7f',b'\xff',b'ab\xff',b'Quest',b'QuestA',b'QuestB',b'x'*300,b'x'*300+b'y',b'x'*299+b'y']
def run(entry,blob,a,b,seen):
    u=Uc(UC_ARCH_X86,UC_MODE_32); u.mem_map(0x400000,0x1c00000)
    for vs,va,rs,rp in SEC: u.mem_write(0x400000+va,exe[rp:rp+rs])
    u.mem_map(AT,0x1000); u.mem_write(AT,bytes(blob)); u.mem_map(0x4000000,0x10000); u.mem_map(0x5000000,0x10000)
    u.mem_write(0x4000000,struct.pack('<II',0x4001000,0x4002000)); u.mem_write(0x4001000,a+b'\0'); u.mem_write(0x4002000,b+b'\0')
    u.mem_write(0x5008000,struct.pack('<II',0x5000100,0x4000004)); u.reg_write(UC_X86_REG_ESP,0x5008000); u.reg_write(UC_X86_REG_ECX,0x4000000)
    keep={UC_X86_REG_EBX:0x11,UC_X86_REG_ESI:0x22,UC_X86_REG_EDI:0x33,UC_X86_REG_EBP:0x44}
    for q,v in keep.items(): u.reg_write(q,v)
    u.hook_add(UC_HOOK_CODE,lambda _u,ad,sz,x: seen.add(ad))
    try: u.emu_start(entry,0x5000100,count=20000)
    except UcError as e: return 'ERR %s'%e
    if u.reg_read(UC_X86_REG_EIP)!=0x5000100: return 'NOEND'
    return (u.reg_read(UC_X86_REG_EAX)&255,u.reg_read(UC_X86_REG_ESP),[u.reg_read(q)==v for q,v in keep.items()],bytes(u.mem_read(0x4000000,0x3000)))
sh=set(); sc_=set(); H={}; bad=0; true=0
for a in W:
    for b in W:
        H[a,b]=run(HOME,code,a,b,sh); c=run(AT,code,a,b,sc_); bad+=c!=H[a,b]
        s=lambda t:[x-256 if x>127 else x for x in t]; true+=(isinstance(H[a,b],tuple) and H[a,b][0]==1)
allh=[i.address for i in cs.disasm(exe[SEC[0][3]+HOME-0x400000-SEC[0][1]:][:88],HOME)]
print('runs',len(H),'differ',bad,'results true',true,'errors',sum(isinstance(v,str) for v in H.values())); print('home instructions never run:',['+%02x'%(x-HOME) for x in allh if x not in sh])
print('copy instructions never run:',['+%02x'%(i.address-AT) for i in cs.disasm(bytes(code),AT) if i.address not in sc_])
f=t=0
for i in range(len(code)):
    m=bytearray(code); m[i]^=1; t+=1
    if any(run(AT,m,a,b,set())!=H[a,b] for a in W[:9] for b in W[:9]): f+=1
    else: print('  one bit changed at +%02x: not found'%i)
print('one bit changed in each byte: found',f,'of',t)
