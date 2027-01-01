"""emu_movie.py OBJ : the 25-byte copy of ~CScriptGameResourceObjectMovieBase in OBJ against Fable.exe's 0x006E7B80. The copy calls Fable.exe's 0x006E7AB0 and both end in Fable.exe's 0x0099A430.
operator delete 0x00BFE9BC and the release function of the counted object are caught: argument and the whole memory at that moment are written down and compared. Also compared: memory at the end, esp, ebx esi edi ebp.
Control: one mistake in each instruction of the copy."""
import sys,os,struct,itertools
from unicorn import *; from unicorn.x86_const import *; import capstone
b=open(sys.argv[1],'rb').read(); m,n,t,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*ns; me=None; i=0; N={}
while i<ns:
    o=ps+18*i; x=b[o:o+8]; x=(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1'); v,s,ty,c,a=struct.unpack_from('<IhHBB',b,o+8); N[i]=x
    if s>0 and c==2 and x=='??1CScriptGameResourceObjectMovieBase@@UAE@XZ': me=s
    i+=1+a
o=20+oh+40*(me-1); sz,rp,rl,ln,nr=struct.unpack_from('<IIIIH',b,o+16); CODE=bytearray(b[rp:rp+sz]); AT,DATA,STK,FN=0x7000000,0x8000000,0x9000000,0x7100000; assert sz==25
for k in range(nr):
    va,sy,ty=struct.unpack_from('<IIH',b,rl+10*k); q=N[sy]; tgt=0x6e7ab0 if q.startswith('??1?$CCountedPointer') else 0x99a430 if q.startswith('??1CBaseObject') else 0x126008c if q.startswith('??_7') else None; assert tgt,q
    struct.pack_into('<I',CODE,va,tgt if ty==6 else (tgt-(AT+va+4))&0xffffffff); print('reloc +%x %s -> %08x'%(va,q,tgt))
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,60)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]; vs,va,rs,ro=struct.unpack_from('<IIII',E,so+8)
u=Uc(UC_ARCH_X86,UC_MODE_32); u.mem_map(0x400000,(va+rs+0xfff)&~0xfff); u.mem_write(0x400000+va,E[ro:ro+rs]); [u.mem_map(p,0x4000) for p in (AT,DATA,STK,FN)]; u.mem_map(0,0x1000)
OBJ,INFO,BLK,END=DATA+0x100,DATA+0x200,DATA+0x300,DATA+0x3f00; HOME=0x6e7b80; REG=(UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP); log=[]; seen=set(); u.mem_write(FN,b'\xc3'); u.mem_write(0xbfe9bc,b'\xc3')
def hook(u_,a,z,_):
    if AT<=a<AT+0x100: seen.add(a)
    if a==FN: log.append(('release',u.reg_read(UC_X86_REG_ECX),bytes(u.mem_read(DATA,0x1000))))
    elif a==0xbfe9bc: log.append(('delete',struct.unpack('<I',u.mem_read(u.reg_read(UC_X86_REG_ESP)+4,4))[0],bytes(u.mem_read(DATA,0x1000))))
u.hook_add(UC_HOOK_CODE,hook)
# states: counted object none or with a count; the base's weak block none, or with its second word zero or not
S_=[(c,k,d) for c in (None,0,1,2,3,7,0x80000000,0xffffffff) for k in (None,0,1,5) for d in (0,DATA+0x500)]
def run(f,s):
    c,k,d=s; mem=bytearray((i*37+11)&0xff for i in range(0x4000)); struct.pack_into('<4I',mem,OBJ-DATA,0x1260ef4,0 if k is None else BLK,d,0 if c is None else INFO)
    if c is not None: struct.pack_into('<3I',mem,INFO-DATA,c,FN,d)
    if k is not None: struct.pack_into('<2I',mem,BLK-DATA,OBJ,k)
    u.mem_write(DATA,bytes(mem)); u.mem_write(0,b'\0'*0x1000); log.clear(); sp=STK+0x2000; u.mem_write(sp,struct.pack('<I',END)); u.reg_write(UC_X86_REG_ESP,sp); u.reg_write(UC_X86_REG_ECX,OBJ); u.reg_write(UC_X86_REG_EFLAGS,2); u.reg_write(UC_X86_REG_EAX,0x5a5a); u.reg_write(UC_X86_REG_EDX,0xa5a5)
    for i,q in enumerate(REG): u.reg_write(q,0x1000+i)
    try: u.emu_start(f,END,count=2000)
    except UcError: return ('fault',)
    if u.reg_read(UC_X86_REG_EIP)!=END: return ('no end',)
    return u.reg_read(UC_X86_REG_ESP)-sp,[u.reg_read(q) for q in REG],bytes(u.mem_read(DATA,0x4000)),tuple(log)
def differ(code): u.mem_write(AT,b'\xcc'*64); u.mem_write(AT,bytes(code)); u.ctl_remove_cache(AT,AT+0x100); return sum(run(AT,s)!=run(HOME,s) for s in S_)
d=differ(CODE); R=[run(HOME,s) for s in S_]; print('states %d: different %d; the home faults in %d; with release %d, with delete %d'%(len(S_),d,sum(len(r)==1 for r in R),sum(len(r)>1 and any(l[0]=='release' for l in r[3]) for r in R),sum(len(r)>1 and any(l[0]=='delete' for l in r[3]) for r in R)))
L=list(capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32).disasm(bytes(CODE),AT)); print('instructions reached %d of %d'%(len({i.address for i in L}&seen),len(L))); f=0; M=[]
for i in L: print('   +%02x %s %s'%(i.address-AT,i.mnemonic,i.op_str))
for i in L:
    o=i.address-AT; M.append((o,i.mnemonic+' left out',bytes(CODE[:o])+b'\x90'*i.size+bytes(CODE[o+i.size:])))
    if i.size==3 and '+' in i.op_str: M.append((o,'offset 4 less',bytes(CODE[:o+2])+bytes([CODE[o+2]-4])+bytes(CODE[o+3:])))
for o,w,c in M:
    k=differ(c); f+=k>0; print('  mistake +%02x %-16s %s'%(o,w,'found in %d'%k if k else 'NOT FOUND'))
print('mistakes found %d of %d'%(f,len(M)))
