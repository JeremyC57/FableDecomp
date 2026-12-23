"""homes.py: the list's landed_row replaced by the row whose OWN function has that name and equals Fable.exe there. -> tmp/homes.tsv: function, list row, true home, note"""
import sys,os;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from rig import *
from names import EXE,SELF
import collections
ADDR=collections.defaultdict(list)
for a,s in SELF.items(): ADDR[s].append(a)
def eq(f,a):
    o=int(a,16)-0x400000; r=bytearray(EXE[o:o+f.n])
    for off,*_ in f.rel: r[off:off+4]=b'\0'*4
    return bytes(r)==f.masked
g=open(ME+'/tmp/homes.tsv','w');k=0
for r in rows():
    n,h=r[1],r[2]; good=eq(funcs(opath(h))[n],h); note='ok'; t=h
    if not good:
        note='LIST_WRONG'; t=''
        for a in ADDR.get(n,[]):
            if a in CAT:
                build(a); F=funcs(opath(a)) if os.path.exists(opath(a)) else {}
                if n in F and eq(F[n],a): t=a;break
    elif SELF.get(h) and SELF[h]!=n: note='ok, row name is '+SELF[h]
    if note!='ok': k+=1; print(n[:70],h,t,note[:110])
    g.write('\t'.join([n,h,t,note])+'\n')
print(k)
