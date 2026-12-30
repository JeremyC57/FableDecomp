#!/usr/bin/env python3
"""emu_peektc.py --exe Fable.exe --repo REPO OBJ... : the copies of CThing::PeekTC<const CTCCarrying> (type 0x46) and
CThing::PeekTC<const CTCWeapon> (type 0x48) in the given objects against the landed functions 0x0059422B and 0x005C155B.
The general memories of emu_valid.py (beside this file, unchanged) hold no component map, so the search ends anywhere. Here make() is wrapped: the memory is a general one, the
bitset of the used components (+0x20, nine words) is random with the bit of the type set in four runs of five, and the component map (+0x44: begin, end, end of storage) is a
sorted array of pairs (type, pointer) with 0 to 8 different types between 0x43 and 0x4A; the type is in it in about half of the runs. CVectorMap::LowerBound runs with
Fable.exe's own code on both sides. The control (--mut) is emu_valid.py's own."""
import sys,os,argparse,random,struct
sys.dont_write_bytecode=True; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import emu_valid as V
TWO=((0x46,0x59422b,'??$PeekTC@$$CBVCTCCarrying@@@CThing@@QBE_NPAPBVCTCCarrying@@@Z'),(0x48,0x5c155b,'??$PeekTC@$$CBVCTCWeapon@@@CThing@@QBE_NPAPBVCTCWeapon@@@Z')); TY=0
p=argparse.ArgumentParser(); p.add_argument('--exe',required=True); p.add_argument('--repo',default='.'); p.add_argument('obj',nargs='+'); a=p.parse_args()
V.OPT=argparse.Namespace(exe=a.exe,repo=a.repo,obj=None,home=None,mem=None,name=None,len=None,mut=True,spec=None,pairs=None)
make0=V.make; seen={}
def make(s,seed):
    arena,this,args,heap0=make0(s,seed); args=list(args); r=random.Random(seed*13+5); q=bytearray(arena); this=V.ARE+0x2000
    for i in range(0x20,0x44): q[this-V.ARE+i]=r.getrandbits(8)
    b=0x20+TY//32*4; w=struct.unpack_from('<I',q,this-V.ARE+b)[0]; bit=1<<(TY%32); struct.pack_into('<I',q,this-V.ARE+b,w&~bit if seed%5==0 else w|bit)
    K=sorted(r.sample(range(0x43,0x4b),r.randrange(9))); v=V.ARE+0x21000
    for i,k in enumerate(K): struct.pack_into('<II',q,v-V.ARE+8*i,k,V.ARE+0x8000+16*k)
    struct.pack_into('<II',q,v-V.ARE+8*len(K),r.choice((TY,TY+1,3)),V.ARE+0x9000)                      # what stands at the end: read when the type is not there
    struct.pack_into('<III',q,this-V.ARE+0x44,v,v+8*len(K),v+8*len(K)+8); args[0]=V.ARE+0x3000
    seen[seed]=(seed%5!=0,TY in K); return bytes(q),this,args,heap0
V.make=make; E=V.Emu(); V.mem('vec:4')
for o in a.obj:
  for TY,HOME,SYM in TWO:
    E.F=V.funcs(o); E.seed=None; E.rc={}; seen.clear(); print('==',os.path.basename(o)); V.show(E,o,HOME,SYM,True)
    print('   runs: %d with the bit set and the type in the map, %d with the bit set only, %d without the bit'%tuple(sum(f(x) for x in seen.values()) for f in (lambda x:x[0] and x[1],lambda x:x[0] and not x[1],lambda x:not x[0])))
