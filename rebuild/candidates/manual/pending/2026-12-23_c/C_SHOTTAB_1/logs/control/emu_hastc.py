#!/usr/bin/env python3
"""emu_hastc.py --exe Fable.exe --repo REPO OBJ... : the copies of ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z in the given objects against the landed function 0x004118C0.
The one stack argument of HasTC is a component type. The general memories of emu_valid.py (beside this file, unchanged) never pass one outside the bitset of 274 bits, so one block
of the home does not run. Here make() is wrapped: the memory is a general one, the type runs through the whole range, and every fifth run passes one outside of it (274 and more);
such a run reaches puts and abort, which are compared as calls up to abort, which ends the run. The control (--mut) is emu_valid.py's own."""
import sys,os,argparse,random
sys.dont_write_bytecode=True; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import emu_valid as V
SYM='?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z'; HOME=0x4118c0
p=argparse.ArgumentParser(); p.add_argument('--exe',required=True); p.add_argument('--repo',default='.'); p.add_argument('obj',nargs='+'); a=p.parse_args()
V.OPT=argparse.Namespace(exe=a.exe,repo=a.repo,obj=None,home=None,mem=None,name=None,len=None,mut=True,spec=None,pairs=None)
make0=V.make; seen=set()
def make(s,seed):
    arena,this,args,heap0=make0(s,seed); args=list(args); r=random.Random(seed); arena=bytearray(arena)
    args[0]=274+r.randrange(3)*r.randrange(200) if seed%5==0 else r.randrange(274)
    args[1]=args[2]=r.randrange(274)                                    # what the emulator hands back for puts and abort: a small number, so that the run can end
    for i in range(0x20,0x44): arena[this-V.ARE+i]=r.getrandbits(8)      # UsingComponents: 274 bits in nine words, set at random
    seen.add(args[0]); return bytes(arena),this,args,heap0
V.make=make; E=V.Emu()
# puts 0x00BFEAF2 and abort 0x00BFEAEC are import thunks (jmp dword ptr [slot]). In the file the two slots hold no address yet; each gets an unmapped one of its own, so the call is recorded.
import struct
for n,t in enumerate((0xbfeaf2,0xbfeaec)):
    op,slot=struct.unpack('<HI',bytes(E.u.mem_read(t,6))); assert op==0x25ff; E.u.mem_write(slot,struct.pack('<I',0x72000000+0x100*n))
V.mem('vec:4')
# Both are __cdecl: they do not read ecx, which the emulator records for every call. In its place stands the text puts gets on the stack (0 for abort, which gets nothing).
txt=[]; run0=E.run
E.u.hook_add(V.UC_HOOK_BLOCK,lambda u,x,z,_: txt.append(struct.unpack('<I',u.mem_read(u.reg_read(V.UC_X86_REG_ESP)+4,4))[0]),begin=0xbfeaf2,end=0xbfeaf2)
def run(*q):
    txt.clear(); o=run0(*q); i=iter(list(txt)); o=o[:2]+([(e[0],e[1],next(i) if e[1]==0x72000000 else 0)+e[3:] if e[0]=='call' and e[1] in (0x72000000,0x72000100) else e for e in o[2]],)+o[3:]
    n=[e[1] for e in o[2] if e[0]=='call']                                # abort never comes back: what home and copy would do after it is not compared, the calls up to it are
    return o[:2]+(o[2][:n.index(0x72000100)+1],{},0,0,0)+o[7:] if 0x72000100 in n else o
E.run=run
for o in a.obj:
    E.F=V.funcs(o); E.seed=None; E.rc={}; seen.clear(); print('==',os.path.basename(o)); V.show(E,o,HOME,SYM,True)
    print('   types used: %d inside the bitset, %d outside'%(sum(x<274 for x in seen),sum(x>=274 for x in seen)))
