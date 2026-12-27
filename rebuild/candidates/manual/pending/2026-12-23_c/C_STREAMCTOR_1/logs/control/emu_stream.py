#!/usr/bin/env python3
"""emu_stream.py --exe Fable.exe --repo REPO OBJ... : the copy of ??_GCMemoryDataInputStream@@UAEPAXI@Z in the given objects against the landed function 0x00485420.
emu_valid.py (beside this file, unchanged) knows containers. Here `this` is a CMemoryDataInputStream of 28 bytes, so make() is wrapped: the class table word at +0 is
0x0123675C, the six words behind it (position, size, source, chunk position, bytes left, source) hold numbers that change with the run, and the one stack argument, the
flag of a deleting destructor, runs through 0, 1, 2, 3. The memory is compared after the run, and the free too. The control (--mut) is emu_valid.py's own."""
import sys,os,argparse,struct
sys.dont_write_bytecode=True; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import emu_valid as V
SYM='??_GCMemoryDataInputStream@@UAEPAXI@Z'; HOME=0x485420; TAB=0x123675c
p=argparse.ArgumentParser(); p.add_argument('--exe',required=True); p.add_argument('--repo',default='.'); p.add_argument('obj',nargs='+'); a=p.parse_args()
V.OPT=argparse.Namespace(exe=a.exe,repo=a.repo,obj=None,home=None,mem=None,name=None,len=None,mut=True,spec=None,pairs=None)
make0=V.make; seen=set()
def make(s,seed):
    arena,this,args,heap0=make0(s,seed); args=list(args) or [0]; args[0]=seed%4; at=this-V.ARE
    size=16*(seed%7); pos=min(size,seed%5); src=0x01239800+4*seed
    arena=arena[:at]+struct.pack('<7I',TAB,pos,size,src+pos,0,size-pos,src)+arena[at+28:]
    seen.add((seed%4,pos,size)); return arena,this,args,heap0
V.make=make; E=V.Emu(); V.mem('vec:4')
for o in a.obj:
    E.F=V.funcs(o); E.seed=None; E.rc={}; seen.clear(); print('==',os.path.basename(o)); V.show(E,o,HOME,SYM,True)
    print('   flags used:',' '.join(str(f) for f in sorted({x[0] for x in seen})),'; states of the stream:',len({x[1:] for x in seen}))
