#!/usr/bin/env python3
"""sample.py TID N : stops the thread N times and prints eip, ebp chain and code addresses on the stack (ptrace, 32-bit thread in a 64-bit kernel)"""
import ctypes as C,sys,time,struct,collections,os
l=C.CDLL('libc.so.6',use_errno=True); l.ptrace.argtypes=[C.c_long,C.c_long,C.c_void_p,C.c_void_p]; l.ptrace.restype=C.c_long
class R(C.Structure): _fields_=[(n,C.c_ulonglong) for n in 'r15 r14 r13 r12 rbp rbx r11 r10 r9 r8 rax rcx rdx rsi rdi orig_rax rip cs eflags rsp ss fs_base gs_base ds es fs gs'.split()]
t=int(sys.argv[1]); n=int(sys.argv[2]); lo,hi=0x401000,0x1400000
for k in range(n):
    if l.ptrace(16,t,None,None)<0: print('attach',os.strerror(C.get_errno())); break
    os.waitpid(t,0x40000000); r=R(); l.ptrace(12,t,None,C.addressof(r)); m=open(f'/proc/{t}/mem','rb',0); st=b''
    try: m.seek(r.rsp&0xffffffff); st=m.read(6000)
    except Exception as e: pass
    l.ptrace(17,t,None,None)
    print('%08x cs %x |'%(r.rip&0xffffffff,r.cs),' '.join('%08x'%v for v in struct.unpack('<%dI'%(len(st)//4),st[:len(st)//4*4]) if lo<=v<0x12f7000)[:260]); time.sleep(.13)
