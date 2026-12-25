"""emu.py ADDR [ARG..]: runs one function of Fable.exe on an object filled with 0xAB; the functions it calls are not run, only noted (address, offset of ecx in the object, stack arguments).
malloc gives blocks of a heap, slot calls through objects do not happen in constructors. -> run(addr,args,size,pre): (log, object bytes, heap)"""
import os,sys,struct
L='$S/lanes/CD2/'; sys.path.insert(0,L+'d6/w/py')
from unicorn import *; from unicorn.x86_const import *
exe=os.environ.get('FABLE_EXE')
X=open(exe,'rb').read(); pe=struct.unpack_from('<I',X,60)[0]; oh=pe+24+struct.unpack_from('<H',X,pe+20)[0]; SE=[struct.unpack_from('<8s4I',X,oh+40*i) for i in range(struct.unpack_from('<H',X,pe+6)[0])]
IMG=bytearray(0x1400000)
for _,vs,v,rs,rp in SE: IMG[v:v+rs]=X[rp:rp+rs]
OBJ,HEAP,STK,THING=0x20000000,0x21000000,0x30000000,0x22000000
def retn(a):            # bytes that the function takes off the stack: its first `ret` / `ret n`, read along the code with objdump
    import subprocess,re,tempfile
    n=0
    while n<0x4000:
        f=tempfile.NamedTemporaryFile(delete=False); f.write(bytes(IMG[a-0x400000:a-0x400000+0x400])); f.close()
        o=subprocess.run(['objdump','-D','-bbinary','-mi386','-Mintel','--no-show-raw-insn','--adjust-vma=%d'%a,f.name],capture_output=True,text=True).stdout; os.unlink(f.name)
        for l in o.split('\n')[7:]:
            m=re.match(r'\s*([0-9a-f]+):\s+ret(?:\s+0x([0-9a-f]+))?\s*$',l)
            if m: return int(m[2] or '0',16)
            m=re.match(r'\s*([0-9a-f]+):\s+jmp\s+0x([0-9a-f]+)\s*$',l)
            if m and not a<=int(m[2],16)<a+0x400: return retn(int(m[2],16))
        return None
_rn={}
MALLOC,FREE,DEL=0xBFEA0E,0xBFEA14,0xBFE9BC
def run(addr,args=(),pre=b'',ecx=OBJ,size=0x400,ret={},into=(),thing={},heapd={}):
    u=Uc(UC_ARCH_X86,UC_MODE_32); u.mem_map(0x400000,0x1400000); u.mem_write(0x400000,bytes(IMG))
    for b,s in((OBJ,0x10000),(HEAP,0x100000),(STK,0x20000),(THING,0x10000)): u.mem_map(b,s)
    u.mem_write(OBJ,b'\xab'*0x1000); u.mem_write(HEAP,b'\xcd'*0x8000); u.mem_write(OBJ,pre); log=[]; heap=[HEAP]
    for k,v in thing.items(): u.mem_write(THING+k,struct.pack('<I',v))
    blocks={}
    for k,v in heapd.items(): u.mem_write(k,struct.pack('<I',v))
    sp=STK+0x10000; u.mem_write(sp,struct.pack('<I',0x3001F000)+b''.join(struct.pack('<I',a&0xffffffff) for a in args)); u.mem_write(0x3001F000,b'\xf4')
    u.reg_write(UC_X86_REG_ESP,sp); u.reg_write(UC_X86_REG_ECX,ecx); st={'in':None}
    end=[addr,addr]
    def leave(target,dst):
        esp=u.reg_read(UC_X86_REG_ESP); ra=struct.unpack('<I',u.mem_read(esp,4))[0]; e=u.reg_read(UC_X86_REG_ECX); a=struct.unpack('<4I',u.mem_read(esp+4,16)); eax=e
        if target==MALLOC:
            eax=heap[0]; heap[0]+=(a[0]+15)&~15; blocks[eax]=a[0]; n=0; log.append(('malloc',a[0]))
        elif target in(FREE,DEL): n=0; log.append(('free' if target==FREE else 'delete',a[0]))
        else:
            if target not in _rn: _rn[target]=retn(target)
            n=_rn[target]; log.append((target,e,a[:max(1,(n or 0)//4)] if n else ()))
            if target in ret: eax=ret[target]
            if e==OBJ and n and a[0]==THING: u.mem_write(OBJ+4,struct.pack('<I',THING))      # a base constructor keeps the thing
        u.reg_write(UC_X86_REG_EAX,eax); u.reg_write(UC_X86_REG_ESP,esp+4+(n or 0)); u.reg_write(UC_X86_REG_EIP,ra)
    def code(uc,a,s,_):
        if a==0x3001F000: uc.emu_stop(); return
        if any(i<=a<i+0x800 for i in into) and not(a!=addr and a in st['fn'] and a not in into): return
        if not (addr<=a<addr+0x1000) or a in(MALLOC,FREE,DEL): leave(a,None); st['x']=1
        elif a!=addr and st.get('fn') and a in st['fn']: leave(a,None)
    u.hook_add(UC_HOOK_CODE,code); st['fn']=run.starts
    try: u.emu_start(addr,0x3001F000,count=20000)
    except UcError as x: log.append(('ERR',str(x),hex(u.reg_read(UC_X86_REG_EIP))))
    return log,bytes(u.mem_read(OBJ,size)),blocks,u
run.starts={int(l.split('\t')[0],16) for l in open(L+'ht/rebuild/manifest/functions.tsv') if l[:8].strip() and all(c in '0123456789abcdef' for c in l[:8])}
if __name__=='__main__':
    lg,ob,bl,u=run(int(sys.argv[1],16),[THING if a=='T' else int(a,16) for a in sys.argv[2:]] or [THING],size=0x270)
    for x in lg: print(*(hex(y) if isinstance(y,int) else y for y in x))
    for i in range(0,0x270,4):
        v=ob[i:i+4]
        if v!=b'\xab'*4: print(hex(i),v.hex())
