"""emu_list_base.py OBJ : ~_List_base<long>: Fable.exe 0x0042AB73 (with its callee clear 0x0042A168) against the copy in the object of row 0x00AC8540.
Compared: order and arguments of every free, the whole memory of header and nodes at each free and at the end, the preserved registers, the stack.
A freed block is filled with 0xDD, so a later read of it shows. Then every instruction of the copy is taken out once (NOPs), and the jumps are turned: each must be noticed."""
import sys,os,struct,random,capstone
from unicorn import *; from unicorn.x86_const import *
S=os.environ['S']; OBJ=sys.argv[1]; SYM='??1?$_List_base@JV?$allocator@J@std@@@std@@QAE@XZ'
src=open(S+'/keep/ED6/cmp3.py').read(); sys.argv=['x']; exec(src[:src.index('\nimport re')])
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; op=struct.unpack_from('<H',E,pe+20)[0]
SEC=[struct.unpack_from('<IIII',E,pe+24+op+40*i+8) for i in range(n)]
def rd(va,n):
    r=va-0x400000
    for vs,v,rs,rp in SEC:
        if v<=r<v+rs: return E[rp+r-v:rp+r-v+n]
sel,code,R=funcs(OBJ)[SYM]; CP=0x2000000; FREE=0xbfea14; code=bytearray(code)
for o,name in R: assert name=='_free'; struct.pack_into('<i',code,o,FREE-(CP+o+4))
code=bytes(code); cs=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); INS=[(i.address-CP,i.size,i.mnemonic+' '+i.op_str) for i in cs.disasm(code,CP)]; assert sum(s for _,s,_ in INS)==len(code)
HP,ST,END=0x3000000,0x4000000,0x5000000
def run(which,mem,obj,c=code,cov=None):
    u=Uc(UC_ARCH_X86,UC_MODE_32); u.mem_map(0x42a000,0x1000); u.mem_write(0x42a000,rd(0x42a000,0x1000)); u.mem_map(0xbfe000,0x1000); u.mem_map(CP,0x1000); u.mem_write(CP,c.ljust(64,b'\xcc')); u.mem_map(HP,0x1000); u.mem_write(HP,mem); u.mem_map(ST,0x2000); u.mem_map(END,0x1000)
    sp=ST+0x1800; u.mem_write(sp,struct.pack('<I',END)); regs={UC_X86_REG_EBX:0x11,UC_X86_REG_ESI:0x22,UC_X86_REG_EDI:0x33,UC_X86_REG_EBP:0x44}
    for r,v in regs.items(): u.reg_write(r,v)
    u.reg_write(UC_X86_REG_ESP,sp); u.reg_write(UC_X86_REG_ECX,obj); log=[]; fault=[]
    def hook(u,a,s,_):
        if cov is not None: cov.add(a)
        if a==FREE:
            e=u.reg_read(UC_X86_REG_ESP); ret,p=struct.unpack('<II',u.mem_read(e,8)); log.append((p,bytes(u.mem_read(HP,0x1000))))
            if HP<=p<HP+0xff0: u.mem_write(p,b'\xdd'*12)
            for r in (UC_X86_REG_EAX,UC_X86_REG_ECX,UC_X86_REG_EDX): u.reg_write(r,0xCCCCCCCC)
            u.reg_write(UC_X86_REG_ESP,e+4); u.reg_write(UC_X86_REG_EIP,ret)
    def bad(u,t,a,s,v,_): fault.append((t in(UC_MEM_READ_UNMAPPED,),a)); return False
    u.hook_add(UC_HOOK_CODE,hook); u.hook_add(UC_HOOK_MEM_UNMAPPED,bad)
    try: u.emu_start(0x42ab73 if which=='exe' else CP,END,count=3000)
    except UcError: return ('fault',log,fault[:1])
    return ('end' if u.reg_read(UC_X86_REG_EIP)==END else 'no end',log,bytes(u.mem_read(HP,0x1000)),tuple(u.reg_read(r) for r in regs),u.reg_read(UC_X86_REG_ESP)-sp)
def make(rng,n):
    m=bytearray(rng.randrange(256) for _ in range(0x1000)); slots=rng.sample(range(8,0xf0),n+1); ad=[HP+16*s for s in slots]; h=ad[0]
    struct.pack_into('<I',m,0x10,h)
    for i,a in enumerate(ad): struct.pack_into('<II',m,a-HP,ad[(i+1)%len(ad)],ad[i-1])
    return bytes(m),HP+0x10
rng=random.Random(5); T=[make(rng,n) for n in [0]*40+[1]*40+[rng.randrange(2,40) for _ in range(400)]]; ce,cc=set(),set(); bad=0
for m,o in T: bad+=run('exe',m,o,cov=ce)!=run('obj',m,o,cov=cc)
print('lists',len(T),'(empty 40, one node 40, 2 to 39 nodes 400): different',bad)
miss=[(hex(a),t) for a,_,t in INS if CP+a not in cc]; print('instructions of the copy',len(INS),'never run',miss)
ex=[i for lo,ln in((0x42ab73,23),(0x42a168,39)) for i in cs.disasm(rd(lo,ln),lo)]; q=[]
for i in ex:
    q.append(i)
print('instructions of 0042ab73 never run',[hex(i.address)+' '+i.mnemonic for i in ex if 0x42ab73<=i.address<0x42ab8a and i.address not in ce])
m=bytearray(T[0][0]); struct.pack_into('<I',m,0x10,0); a,b=run('exe',bytes(m),HP+0x10),run('obj',bytes(m),HP+0x10); print('null head: Fable.exe',a[0],len(a[1]),a[2],'| copy',b[0],len(b[1]),b[2])
few=T[:3]+T[40:43]+T[80:100]; base=[run('exe',m,o) for m,o in few]; sur=[]; cnt=0
for a,s,t in INS:
    V=[('out',code[:a]+b'\x90'*s+code[a+s:])]
    if t[0]=='j': V.append(('turned',code[:a]+bytes([code[a]^1])+code[a+1:]))
    for w,c in V:
        cnt+=1
        if all(run('obj',m,o,c)==r for (m,o),r in zip(few,base)): sur.append((hex(a),t,w))
print('planted mistakes',cnt,'not noticed',sur)
import re
mask={o+k for o,_ in R for k in range(4)}; pat=b''.join(b'.' if i in mask else re.escape(bytes([x])) for i,x in enumerate(code)); hit=[]
for vs,v,rs,rp in SEC[:1]:
    for x in re.finditer(b'(?s)'+pat,E[rp:rp+rs]): hit.append('%08x'%(0x400000+v+x.start()))
print('the 62 bytes in Fable.exe, call targets masked:',len(hit),hit[:12])
for h in hit[:12]: print('  ',h,['%08x'%((int(h,16)+o+4+struct.unpack('<i',rd(int(h,16)+o,4))[0])&0xffffffff) for o,_ in R])
