"""fov_emu.py : 006a7270 (view cone test) of Fable.exe and the copy in 00803d60 at the head and in the trial, run on points where the order of the three squares decides; x87 at 53 bits, as the game runs (D3DCREATE_FPU_PRESERVE, _controlfp(_PC_53))"""
import sys,os; sys.argv=['x','','w/J/w/used/obj']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); import emu3
from emu3 import *; N='??RCThingFilter_IsInFOV@@QBE_NABVC3DVector@@@Z'; u=E.u; f=lambda h: struct.unpack('>f',bytes.fromhex(h))[0]
P_=[('3d486afe','3db29716','3aa644eb'),('3d8597b8','3d9b2c46','3b057bd3'),('3d861f81','3d9ac531','3967443c'),('3d9cb36f','3d83db18','3a3085e5')]
def go(e,p,d,cosf):
    a=AR+0x100; u.mem_write(a,struct.pack('<8fI',0,0,0,*d,cosf,0,1)); u.mem_write(a+0x100,struct.pack('<3f',*p)); sp=M.STK+0x30000; u.mem_write(sp,struct.pack('<II',M.SENT,a+0x100)); u.reg_write(M.UC_X86_REG_ESP,sp); u.reg_write(M.UC_X86_REG_ECX,a); u.reg_write(M.UC_X86_REG_FPCW,0x27f)
    try: u.emu_start(e,M.SENT)
    except M.UcError: pass
    assert u.reg_read(M.UC_X86_REG_EIP)==M.SENT; return u.reg_read(M.UC_X86_REG_EAX)&255
t=rd(0x13ce558,512); print('table in the file all zero:',not any(t))
tb=[]
for i in range(128):
    ex=126+(i>>6) if not i>>6 else 127; x=(1+((i&63)+.5)/64)*2.0**(ex-127); r=x**-.5; q=(0x17c-ex)>>1; tb.append(int((r/2.0**(q-127)-1)*256)&255)
u.mem_write(0x13ce558,struct.pack('<128I',*tb))
for p in P_:
    v=[f(x) for x in p]; d=[-x for x in v]; res=[go(0x6a7270,v,d,0.5)]
    for D in('w/J/w/used/obj/','w/F5/o/'): K.D=D; E.obs={}; e,_,_=E.link('00803d60',N); res.append(go(e,v,d,0.5))
    print(p,'looking away: Fable.exe',res[0],'copy of the head',res[1],'copy of the trial',res[2],'| looking at it:',go(0x6a7270,v,v,0.5))
