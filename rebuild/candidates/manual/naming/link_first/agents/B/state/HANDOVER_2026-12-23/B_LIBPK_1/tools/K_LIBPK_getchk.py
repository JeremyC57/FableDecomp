# getchk.py : directed test of the copy ?GetChecked@CAutoDeletePointer in the object of 00c174a0 (HEAD) against retail 00c17740, null pointer included.
# Fable.exe is mapped as it stands. The CString constructor 00c0bfe0 and what it calls run as retail code. The import lstrlenA (0x0143FD88) is a strlen. Every other call is recorded: address, ecx, edx or stack value;
# text pointers by their text, the string object by what it holds at that moment (address of its characters and the text). Python with unicorn: PYTHONPATH=SR28/uclib.
import os,struct,sys,kl
from unicorn import *; from unicorn.x86_const import *
EXE=os.environ['FABLE_EXE']; d=open(EXE,'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]; IB=0x400000; CO,STK,DAT,FS=0x20000000,0x30000000,0x40000000,0
NM={'__except_list':0,'?_afxPchNil@@3PADA':0x139c900,'??0CString@@QAE@PBD@Z':0xc0bfe0,'??6CString@@QAIAAV0@PBD@Z':0xc0dec0,'??6CString@@QAIAAV0@J@Z':0xc0df00,'?g_pfnErrorReport@@3P6IXPBD@ZA':0x143bb2c,'??1CString@@QAE@XZ':0xc0ba40,'??0CDebugBreak@@QAE@XZ':0xc16750}
def objdata(obj):   # symbol -> bytes of its section from the symbol on (string literals)
    b=open(obj,'rb').read(); _,ns,_,ps,nn,oh,_=struct.unpack('<HHIIIHH',b[:20]); st=ps+18*nn; R={}; i=0
    while i<nn:
        e=b[ps+18*i:ps+18*i+18]; nm=e[:8]; nm=b[st+struct.unpack('<I',nm[4:])[0]:].split(b'\0',1)[0] if nm[:4]==b'\0\0\0\0' else nm.rstrip(b'\0')
        v,sc=struct.unpack('<Ih',e[8:14])
        if sc>0:
            h=b[20+oh+40*(sc-1):][:40]; rs,rp=struct.unpack('<II',h[16:24]); R[nm.decode('latin1')]=b[rp+v:rp+rs]
        i+=1+e[17]
    return R
OBJ='sel/K_LIBPK/selpick/w/00c174a0.obj'; SY='?GetChecked@CAutoDeletePointer@@QAEPAXXZ'; c,rel,_=kl.funcs(OBJ)[SY]; lit=objdata(OBJ); c=bytearray(c); pool=bytearray()
for off,t,s in rel:
    ad=struct.unpack_from('<I',c,off)[0]
    if s in NM: v=NM[s]
    elif s.startswith('__ehhandler'): v=0x1211ea8
    elif s.startswith('??_C@'): v=DAT+0x8000+len(pool); pool+=lit[s].split(b'\0')[0]+b'\0'
    else: sys.exit('open: '+s)
    struct.pack_into('<I',c,off,(v+ad-(CO+off+4 if t==20 else 0))&0xffffffff)
def run(start,ptr,report):
    u=Uc(UC_ARCH_X86,UC_MODE_32); sz=(max(s[2]+max(s[1],s[3]) for s in S)+0xffff)&~0xffff; u.mem_map(IB,sz)
    for s in S: u.mem_write(IB+s[2],d[s[4]:s[4]+s[3]])
    for a in (CO,STK,DAT,FS): u.mem_map(a,0x10000)
    u.mem_map(0x7fff0000,0x1000); u.mem_write(CO,bytes(c)); u.mem_write(DAT+0x8000,bytes(pool)); u.mem_write(DAT,struct.pack('<I',ptr)); u.mem_write(0x143bb2c,struct.pack('<I',0x7fff0100 if report else 0))
    u.mem_write(FS,struct.pack('<I',0xffffffff)); sp=STK+0x8000; u.mem_write(sp,struct.pack('<I',0x7fff0000))
    for r,v in ((UC_X86_REG_ESP,sp),(UC_X86_REG_ECX,DAT),(UC_X86_REG_EBX,0x11),(UC_X86_REG_ESI,0x22),(UC_X86_REG_EDI,0x33),(UC_X86_REG_EBP,0x44)): u.reg_write(r,v)
    rd=lambda a:struct.unpack('<I',u.mem_read(a,4))[0]
    def text(p):
        try: return bytes(u.mem_read(p,80)).split(b'\0')[0].decode('latin1')
        except UcError: return '?%x'%p
    u.mem_write(0x143fd88,struct.pack('<I',0x7fff0200))   # import lstrlenA
    L=[]; hits=set()
    def hook(uc,a,size,_):
        hits.add(a)
        if a==0x7fff0200:
            e=u.reg_read(UC_X86_REG_ESP); u.reg_write(UC_X86_REG_EAX,len(text(rd(e+4)))); r=rd(e); u.reg_write(UC_X86_REG_ESP,e+8); u.reg_write(UC_X86_REG_EIP,r); return
        if a not in (0xc0dec0,0xc0df00,0xc0ba40,0xc16750,0x7fff0100): return
        e=u.reg_read(UC_X86_REG_ESP); ecx,edx=u.reg_read(UC_X86_REG_ECX),u.reg_read(UC_X86_REG_EDX); ret=rd(e)
        if a==0xc0dec0: L.append(('<< text',hex(rd(ecx)),repr(text(rd(ecx))),text(edx)))
        elif a==0xc0df00: L.append(('<< long',hex(rd(ecx)),edx))
        elif a==0xc0ba40: L.append(('~CString',hex(rd(ecx))))
        elif a==0x7fff0100: L.append(('report',repr(text(ecx))))
        else: L.append(('break',))
        u.reg_write(UC_X86_REG_EAX,ecx); u.reg_write(UC_X86_REG_EDX,0xdead0001); 
        if a!=0xc0df00 and a!=0xc0dec0: u.reg_write(UC_X86_REG_ECX,0xdead0002)
        u.reg_write(UC_X86_REG_ESP,e+4); u.reg_write(UC_X86_REG_EIP,ret)
    u.hook_add(UC_HOOK_CODE,hook)
    try: u.emu_start(start,0x7fff0000,count=20000)
    except UcError as e: sys.exit("stopped at %x: %s; calls so far %s"%(u.reg_read(UC_X86_REG_EIP),e,L))
    regs=[u.reg_read(r) for r in (UC_X86_REG_EAX,UC_X86_REG_EBX,UC_X86_REG_ESI,UC_X86_REG_EDI,UC_X86_REG_EBP)]
    return L,regs,u.reg_read(UC_X86_REG_ESP)-sp,rd(FS),rd(DAT),len(hits)
bad=0
for ptr in (0,DAT+0x100):
    for rep in (0,1):
        h=run(0xc17740,ptr,rep); k=run(CO,ptr,rep); same=h[:5]==k[:5]; bad+=not same
        print('pointer','null' if not ptr else 'set','| report function','set' if rep else 'null','|','same' if same else 'DIFFERS','| instructions run: home',h[5],'copy',k[5],'(constructor included)'); 
        for x in h[0]: print('     home',*x)
        if not same: print('     copy',k)
        else: print('     copy: the same',len(k[0]),'calls with the same values; eax',hex(k[1][0]),'stack',k[2])
print('RESULT','same in all 4 cases' if not bad else 'DIFFERS')
