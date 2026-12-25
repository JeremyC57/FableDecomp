"""slot0.py VTGATE_LOG HAND.tsv   (run in a tree that stands on HEAD; needs FABLE_EXE; nothing else)
Reads slot 0 of every class table of the log in Fable.exe and prints each home whose name is not ??_G / ??_E.
VTGATE_LOG = vtgate2 output of the trial objects (lines "ROW.obj TABLE retail ADDRESS slots N"); HAND.tsv = owner old new target (self lines give the kit's new names).
A line printed is not always a fault: __purecall, and classes without a virtual destructor, have another function in slot 0. A stand-in name there is a fault."""
import sys,re,os,struct,subprocess
X=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',X,60)[0]; n,o=struct.unpack_from('<H',X,pe+6)[0],struct.unpack_from('<H',X,pe+20)[0]
SEC=[struct.unpack_from('<IIII',X,pe+24+o+40*i+8) for i in range(n)]
def dw(a):
    a-=0x400000
    for vs,va,rs,rp in SEC:
        if va<=a<va+rs: return struct.unpack_from('<I',X,rp+a-va)[0]
s={}
for l in subprocess.run(['git','show','HEAD:rebuild/oracles/self_symbols.tsv'],capture_output=True,text=True,errors='replace').stdout.split('\n'):
    q=l.split('\t')
    if len(q)>1: s.setdefault(q[0],set()).add(q[1])
for l in open(sys.argv[2]):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[0]==q[3]: s[q[0]]={q[2]}
def name(v):
    if v in s: return s[v]
    f=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%v],capture_output=True,text=True).stdout.split()
    if not f: return {'NO LANDED ROW'}
    m=re.search(r'^// Leaf: (\S+)',open(f[0],errors='replace').read(),re.M); return {m[1]} if m else {'NO SELF, NO LEAF LINE: read '+f[0]}
T={}
for l in open(sys.argv[1]):
    m=re.search(r'(\w{8})\.obj (\S+) retail (\w{8}) slots (\d+)',l)
    if m: T.setdefault(m[3],set()).add(m[2])
if not T: sys.exit('slot0: no table line in '+sys.argv[1])
H={}
for t in sorted(T):
    v='%08x'%dw(int(t,16)); a=name(v)
    if not all(x.startswith(('??_G','??_E')) for x in a): H.setdefault((v,tuple(sorted(a))),[]).append(t+' '+sorted(T[t])[-1][:70])
print(len(T),'tables,',len(H),'homes in slot 0 that are not ??_G / ??_E')
for (v,a),t in sorted(H.items()): print(v,' | '.join(a)[:110],'\n     ','; '.join(t))
