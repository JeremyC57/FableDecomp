"""cmpat.py OBJ OWNERSUBSTR HOMEADDR: calls of a copy (home known) against Fable.exe: callee copies in the object compared with the bytes at the address Fable.exe calls"""
import sys,struct
S='SCRATCH/'
sys.path.insert(0,S+'lanes/CB3/in/C_NEWROWS_1/control');import fill_bytes as F
from capstone import *
exe=S+'dl/game/Fable The Lost Chapters/Fable.exe'
d,sec,sy=F.read(sys.argv[1])
def body(n):
    s=[x for x in sy.values() if x[0]==n and x[2]>0]
    if not s:return None
    h=sec[s[0][2]-1];b=d[h[4]:h[4]+h[3]];rel={}
    for k in range(h[7]):
        q,y=struct.unpack_from('<II',d,h[5]+10*k);rel[q]=(sy[y][0],struct.unpack_from('<H',d,h[5]+10*k+8)[0])
    return b,rel
def cmp(n,a,seen,dep=0):
    if (n,a) in seen or dep>4:return
    seen.add((n,a));r=body(n)
    if r is None:return
    b,rel=r;R=F.retail(exe,'%08x'%a,len(b));m={i for q in rel for i in range(q,q+4)}
    df=[i for i in range(len(b)) if i not in m and b[i]!=R[i]]
    print('  '*dep+'%08x'%a,len(b),'EQUAL' if not df else 'DIFF at %x (%d)'%(df[0],len(df)),n[:110])
    if df:return
    for q,(t,ty) in sorted(rel.items()):
        if ty==0x14:cmp(t,a+q+4+struct.unpack_from('<i',R,q)[0],seen,dep+1)
own=[x[0] for x in sy.values() if x[2]>0 and sys.argv[2] in x[0]]
for n in dict.fromkeys(own):cmp(n,int(sys.argv[3],16),set())
