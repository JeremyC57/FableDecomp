"""emu.py OUT : deflateInit2_ 0x00C01F90, deflate 0x00C006A0 and deflateEnd 0x00C00AE0 of Fable.exe in the emulator (unicorn) on the texts at levels 1, 6, 9 and with a Z_SYNC / Z_PARTIAL flush in the middle; packed bytes to OUT/<text>_<level>_<flush>.bin"""
import sys,os,struct,time; from unicorn import *; from unicorn.x86_const import *; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); from texts import *
OUT=sys.argv[1]; os.makedirs(OUT,exist_ok=True); EXE=open(os.environ['FABLE_EXE'],'rb').read(); e=struct.unpack_from('<I',EXE,60)[0]; n=struct.unpack_from('<H',EXE,e+6)[0]; o=struct.unpack_from('<H',EXE,e+20)[0]
U=Uc(UC_ARCH_X86,UC_MODE_32); U.mem_map(0x400000,(struct.unpack_from('<I',EXE,e+24+56)[0]+0xfff)&~0xfff)
for i in range(n):
    vs,va,rs,ro=struct.unpack_from('<IIII',EXE,e+24+o+40*i+8); U.mem_write(0x400000+va,EXE[ro:ro+min(rs,vs or rs)])
H=0x20000000; U.mem_map(H,0x2000000); U.mem_map(0x30000000,0x200000); SP=0x301f0000; STOP=0x40000000; U.mem_map(STOP,0x1000); ZA,ZF=STOP+0x100,STOP+0x200; U.mem_write(STOP,b'\x90'*0x1000); top=[0]
U.mem_write(ZA,b'\xc3'); U.mem_write(ZF,b'\xc3')
def alloc(uc,a,s,u):
    if a==ZA: sp=uc.reg_read(UC_X86_REG_ESP); q,c,z=struct.unpack('<III',uc.mem_read(sp+4,12)); p=H+0x1000000+top[0]; top[0]+=(c*z+31)&~15; uc.reg_write(UC_X86_REG_EAX,p)
U.hook_add(UC_HOOK_CODE,alloc,begin=ZA,end=ZA)
def call(f,*a):
    sp=SP-4*len(a); U.mem_write(sp,struct.pack('<%dI'%len(a),*[x&0xffffffff for x in a])) if a else None; U.mem_write(sp-4,struct.pack('<I',STOP)); U.reg_write(UC_X86_REG_ESP,sp-4); U.reg_write(UC_X86_REG_EFLAGS,2); U.emu_start(f,STOP); return struct.unpack('<i',struct.pack('<I',U.reg_read(UC_X86_REG_EAX)))[0]
VER=H+0x100; U.mem_write(VER,b'1.2.1\0'); ZS=H+0x200; IN=H+0x1000; OB=H+0x100000
def pack(d,level,flush):
    top[0]=0; U.mem_write(H+0x1000000,b'\xa5'*0x60000); U.mem_write(IN,d+b'\0'); z=[0]*14; z[8]=ZA; z[9]=ZF; U.mem_write(ZS,struct.pack('<14I',*z)); r=call(0xc01f90,ZS,level,8,15,8,0,VER,56); assert r==0,r
    h=len(d)//2 if flush else len(d); cut=[(0,h,flush)] if flush else []; cut.append((h if flush else 0,len(d),4)); done=0; log=[]
    U.mem_write(ZS+12,struct.pack('<II',OB,0x40000))
    for a,b,f in cut: U.mem_write(ZS,struct.pack('<II',IN+a,b-a)); log.append(call(0xc006a0,ZS,f))
    assert log[-1]==1,log; n=struct.unpack('<I',U.mem_read(ZS+20,4))[0]; ad=struct.unpack('<I',U.mem_read(ZS+48,4))[0]; dt=struct.unpack('<I',U.mem_read(ZS+44,4))[0]; b=bytes(U.mem_read(OB,n)); call(0xc00ae0,ZS); return b,ad,dt
import zlib
for name,d in texts():
    for l in LEVELS:
        for f in(0,1,2):
            t=time.time(); b,ad,dt=pack(d,l,f); ok=zlib.decompress(b)==d; open(OUT+'/%s_%d_%d.bin'%(name,l,f),'wb').write(b); print(name,len(d),'level',l,'flush',f,'packed',len(b),'unpacks' if ok else 'WRONG','data_type',dt,'%.1fs'%(time.time()-t),flush=True)
