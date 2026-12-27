#!/usr/bin/env python3
"""emu_stategroup.py --exe Fable.exe --repo REPO OBJ... : the copy of ??_GCAIStateGroupBase@@UAEPAXI@Z in the given objects against the landed function 0x008FD29B.
emu_valid.py (beside this file, unchanged) knows containers. Here `this` is a CAIStateGroupBase of 20 bytes, so make() is wrapped: the class table word at +0 is
0x01288C60, Name (+0x0C) points to string data whose first word, the count of users, runs from 1 to 4, and the one stack argument, the flag of a deleting destructor,
runs through 0, 1, 2, 3. The memory is compared after the run, and the free too. The control (--mut) is emu_valid.py's own."""
import sys,os,argparse,struct
sys.dont_write_bytecode=True; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import emu_valid as V
SYM='??_GCAIStateGroupBase@@UAEPAXI@Z'; HOME=0x8fd29b; TAB=0x1288c60
p=argparse.ArgumentParser(); p.add_argument('--exe',required=True); p.add_argument('--repo',default='.'); p.add_argument('obj',nargs='+'); a=p.parse_args()
V.OPT=argparse.Namespace(exe=a.exe,repo=a.repo,obj=None,home=None,mem=None,name=None,len=None,mut=True,spec=None,pairs=None)
make0=V.make; seen=set()
def make(s,seed):
    arena,this,args,heap0=make0(s,seed); args=list(args) or [0]; args[0]=seed%4; at=this-V.ARE; users=1+(seed//4)%4; d=0x30000+16*(seed%64)
    arena=arena[:at]+struct.pack('<5I',TAB,0,seed%3,V.ARE+d,seed%7)+arena[at+20:]
    arena=arena[:d]+struct.pack('<4I',users,0,0,0)+arena[d+16:]
    seen.add((seed%4,users)); return arena,this,args,heap0
V.make=make; E=V.Emu(); V.mem('vec:4')
for o in a.obj:
    E.F=V.funcs(o); E.seed=None; E.rc={}; seen.clear(); print('==',os.path.basename(o)); V.show(E,o,HOME,SYM,True)
    print('   flags used:',' '.join(str(f) for f in sorted({x[0] for x in seen})),'; counts of users of the name:',' '.join(str(f) for f in sorted({x[1] for x in seen})))
    # the calls themselves: every entry into ~CCharString, ~CBaseClass and operator delete with its object, home against copy, by flag; the home reaches the
    # first two through ~CAIStateGroupBase 0x008FD288, 0x00918190's copy has that function expanded
    log=[]; W={0x99eae0:'~CCharString',0x99a2e0:'~CBaseClass'}; hk=[E.u.hook_add(V.UC_HOOK_BLOCK,lambda u,ad,z,_:log.append((W[ad],u.reg_read(V.UC_X86_REG_ECX))),begin=w,end=w) for w in W]
    E.ob(o) if hasattr(E,'ob') else None; e,end,unk=E.link(o,SYM); T={}; bad=0
    for sd in range(V.SD):
        r=[]
        for entry,n in ((HOME,28),(e,end-e)):
            log.clear(); x=E.run(entry,(entry,entry+n),4,sd,0); r.append((x[0],x[1],tuple((f,c-E.this) for f,c in log),tuple((f,c-E.this) for f,c in x[2])))
        fl=E.args[0]&1; bad+=r[0]!=r[1]; T.setdefault(fl,{}).setdefault(r[0]==r[1],set()).add(r[1])
    for h in hk: E.u.hook_del(h)
    for fl in sorted(T): print('   flag bit',fl,'set' if fl else 'not set:' ,'; same calls:',True in T[fl] and False not in T[fl],'; sequences (function, object - this):',sorted(T[fl].get(True,[]))[:3])
    print('   runs compared call by call',V.SD,'different',bad)
