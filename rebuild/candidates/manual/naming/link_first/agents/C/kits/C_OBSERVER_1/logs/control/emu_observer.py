#!/usr/bin/env python3
"""emu_observer.py --exe Fable.exe --repo REPO OBJ... : the copies of ??_GCObserver@NUISystem@@UAEPAXI@Z in the given objects against the landed function 0x0052E2F0.
emu_valid.py (beside this file, unchanged) knows a member function whose `this` is a tree. Here `this` is an object that has the tree at +4 (std::set<EEvent> EventsToObserve),
so make() is wrapped: the tree is the one emu_valid.py builds (0 to 9 nodes, ordered and coloured as real insertions leave it), `this` points 4 bytes before it, and the one
stack argument, the flag of a deleting destructor, runs through 0, 1, 2, 3. In every tenth run the header node is missing (null, no elements): no constructor leaves the object
so, but home and copy both test for it before the free, and only such a run takes that branch. The control (--mut) is emu_valid.py's own: one mistake at every branch, constant and call."""
import sys,os,argparse
sys.dont_write_bytecode=True; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import emu_valid as V
SYM='??_GCObserver@NUISystem@@UAEPAXI@Z'; HOME=0x52e2f0
p=argparse.ArgumentParser(); p.add_argument('--exe',required=True); p.add_argument('--repo',default='.'); p.add_argument('obj',nargs='+'); a=p.parse_args()
V.OPT=argparse.Namespace(exe=a.exe,repo=a.repo,obj=None,home=None,mem=None,name=None,len=None,mut=True,spec=None,pairs=None)
make0=V.make; seen=set(); nul=set()
def make(s,seed):
    arena,this,args,heap0=make0(s,seed); args=list(args); args[0]=seed%4; at=this-V.ARE
    if seed%10==7: arena=arena[:at]+b'\0'*8+arena[at+8:]; nul.add(seed)
    seen.add((seed%4,int.from_bytes(arena[this+4-V.ARE:this+8-V.ARE],'little')))
    return arena,this-4,args,heap0
V.make=make; E=V.Emu(); V.mem('tree:4:null')
for o in a.obj:
    E.F=V.funcs(o); E.seed=None; E.rc={}; seen.clear(); nul.clear(); print('==',os.path.basename(o)); V.show(E,o,HOME,SYM,True)
    print('   flags and numbers of nodes used:',' '.join('%d:%s'%(f,','.join(str(n) for g,n in sorted(seen) if g==f)) for f in range(4)),'; without a header node:',len(nul),'runs')
