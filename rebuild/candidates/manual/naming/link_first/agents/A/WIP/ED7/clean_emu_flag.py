#!/usr/bin/env python3
"""emu_flag.py : does ??_GCSubtitleRenderer in the object of 0x00443E20 (30 bytes) do the same as 0x004942A2 (28 bytes)? Uses emu_valid.py, unchanged, beside this file.
`this` is any object, the argument is the flag: 0, 1, 2, 3, 0x7ffffffe, 0x80000001 in turn. Home and copy both call the destructor at 0x00443E20; its code is not run, a jump to a
far address stands there, so that the call is noted with its object and returns (on made-up memory the real one does not come to an end). Then wrong variants of the copy.
  PYTHONPATH=<folder with unicorn and capstone> python3 emu_flag.py Fable.exe REPO 00443e20.obj"""
import os,sys,struct,collections as C; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import emu_valid as E
H,N,DT=0x4942a2,'??_GCSubtitleRenderer@@UAEPAXI@Z',0x443e20; EXE,REPO,OBJ=sys.argv[1:4]; FL=(0,1,2,3,0x7ffffffe,0x80000001); runs=C.defaultdict(C.Counter)
def make(s,seed): s.fill(60+seed%30); a=list(s.args); a[0]=FL[seed%6]; return bytes(s.arena),s.this,a,s.heap0
E.make=make; init0=E.Emu.__init__; run0=E.Emu.run
def init(s): init0(s); s.u.mem_write(DT,b'\xe9'+struct.pack('<i',0x71000000-DT-5))
def run(s,entry,rng,npop,seed,k):
    o=run0(s,entry,rng,npop,seed,k); far=sum(x[0]=='call' and x[1]==0x71000000 and x[2]==s.this for x in o[2]); rest=[x for x in o[2] if x[0]!='call']
    runs['home' if entry==H else 'copy'][(s.args[0],o[1],far,len(rest),all(x[1]==s.this for x in rest),o[4]==s.this)]+=1; return o
E.Emu.__init__=init; E.Emu.run=run; sys.argv=['emu_flag.py','--exe',EXE,'--repo',REPO,OBJ,'%08x'%H,'--name',N,'--mem','flag:4']; E.main()
print('who   flag        runs  ended  destructor(this)  delete calls  on this  returns this')
for w in('home','copy'):
    for (f,ok,far,d,a,r),n in sorted(runs[w].items()): print('%s  0x%08x  %4d  %-5s  %d                 %d             %-5s    %s'%(w,f,n,ok,far,d,a if d else '-',r))
sys.argv.append('--mut'); print('the control of emu_valid.py'); E.main()
code=E.funcs(OBJ)[N][0]; print('further wrong variants'); bad=n=0; M=E.Emu(); M.seed=None; M.F=E.funcs(OBJ); E.mem('flag:4')
for x,y,t in(('f644240801','f644240802','tests bit 1'),('f644240801','f644240803','tests bits 0 and 1'),('f644240801','f6442408ff','tests the whole low byte'),('f644240801','f644240c01','reads the next argument'),
             ('8bf1','8bf2','another object'),('56e8','51e8','frees another pointer'),('8bc6','8bc0','returns another value'),('c20400','c20800','removes two arguments'),('83c404','83c400','leaves the argument of delete')):
    x,y=bytes.fromhex(x),bytes.fromhex(y); at=code.rfind(x) if t=='frees another pointer' else code.find(x); assert at>=0,t
    v=E.one(M,OBJ,H,N,lambda m,e,cb: m.u.mem_write(e+at,y))[0]; n+=1; bad+=v[0]=='differs'; print('  +%02x %s -> %s  %-30s %s  %s'%(at,x.hex(),y.hex(),t,v[0],v[3][:90]))
print('  noticed %d of %d'%(bad,n))
