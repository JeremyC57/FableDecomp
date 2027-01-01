"""emu_set.py SPEC : account B's emu_valid.py (not changed) on memory in which chosen words hold chosen values, for functions whose blocks need one value (a mode, a float that must come out as 0).
SPEC lines: HOME <tab> OBJ <tab> SET <tab> STUB <tab> SYMBOL or nothing
  SET   word=v1/v2/...;word=...   word: hex offset from `this`, or a0, a1 .. (stack argument) or edx. In run n each word takes value n modulo the number of its values; f1.0 = a float; * leaves the random word;
        @in = pointer to a memory input stream (position +4, data +0xc, bytes left +0x14); @obj = pointer to 0x100 random words inside the arena; @null0 = 0
  STUB  addresses of called functions, comma separated, or -: their first bytes become "store ecx, edx and, when N is given, the first stack argument in the arena, return, take N bytes off" (addr:N): what is passed is compared, the body is not run
Prints emu_valid's table. All 90 general runs are used, with the words set."""
import sys,os,struct
S=os.environ['S']; sys.path[:0]=[S+'/research/RS4/work/py',os.environ['W']+'/rebuild/candidates/manual/naming/link_first/agents/B/state']; sys.dont_write_bytecode=True
import emu_valid as V
from types import SimpleNamespace as N
V.OPT=N(exe=os.environ['FABLE_EXE'],repo=os.environ['W'],obj=None,home=None,mem=None,name=None,len=None,mut=True,spec='x',pairs=None)
E=V.Emu(); A=V.ARE; of=V.Emu.fill; SET=[]
def val(x,i):
    if x[0]=='f': return struct.unpack('<I',struct.pack('<f',float(x[1:])))[0]
    return {'@in':A+0x30000+0x200*(i%8),'@obj':A+0x20000+0x40*i}.get(x) if x[0]=='@' else int(x,0)&0xffffffff
def fill(s,seed):
    of(s,seed); u=s.u; ar=list(s.args)
    for i in range(8): u.mem_write(A+0x30000+0x200*i,struct.pack('<7I',A+0x1000,0x10*i,0,A+0x34000+0x100*i,7,(0x100,0x40,3,0)[i%4] if i else 0x100,0))
    for w,vs in SET:
        x=vs[seed%len(vs)] if w[0]!='a' or len(vs)<2 else vs[seed%len(vs)]
        if x=='*': continue
        v=val(x,SET.index((w,vs)))
        if w[0]=='a': ar[int(w[1:])]=v
        elif w=='edx': ar[8]=v
        else: u.mem_write(s.this+int(w,16),struct.pack('<I',v))
    s.args=ar
V.Emu.fill=fill
print('home\tobject\tbytes_copy_home\tbehaviour\truns\tblocks_home_copy\tmistakes_found_tried\tnot_found\tnote\tsymbol')
for l in open(sys.argv[1]):
    q=(l.rstrip('\n').split('\t')+['']*5)[:5]
    if not q[0] or q[0][0]=='#': continue
    SET[:]=[(x.split('=')[0],x.split('=')[1].split('/')) for x in q[2].split(';') if x and x!='-']; V.mem('-'); V.SD=90; E.seed=None; E.fc.clear(); E.F=V.funcs(q[1]); h=int(q[0],16)
    E.u.mem_write(V.IB,E.im)
    for t in q[3].split(','):
        if t and t!='-': a,n=(t.split(':')+['0'])[:2]; E.u.mem_write(int(a,16),b'\x89\x0d'+struct.pack('<I',A+0x3f000)+b'\x89\x15'+struct.pack('<I',A+0x3f004)+(b'\x8b\x44\x24\x04\xa3'+struct.pack('<I',A+0x3f008) if int(n) else b'')+(b'\xc3' if not int(n) else b'\xc2'+struct.pack('<H',int(n))))
    V.show(E,q[1],h,q[4] or V.pick(E.F,h),True,True)
