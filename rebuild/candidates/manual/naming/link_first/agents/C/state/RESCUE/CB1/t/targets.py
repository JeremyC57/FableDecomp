# targets.py HAND.tsv OBJDIR : every '-' target of a row whose object is in OBJDIR is read in Fable.exe at the relocation of the row's own function; unwind rows take the parent's address (ne4 funclets)
import sys,struct,re
from lib import *
import cmpx
H=[l.rstrip('\n').split('\t') for l in open(sys.argv[1])]; D=sys.argv[2]; M={}; n=0
def own(a):
    if a in M: return M[a]
    M[a]={}; o=D+'/%s.obj'%a
    if not os.path.exists(o): return M[a]
    t=open(W+'/'+src(a),encoding='latin1').read(); leaf=re.search(r'^// Leaf: (\S+)',t,re.M)[1]; x=cmpx.sec(o,leaf)
    if not x: return M[a]
    b,R=x; e=rd(int(a,16),len(b))
    for k,s in R:
        add=struct.unpack_from('<i',b,k)[0]; v=struct.unpack_from('<I',e,k)[0]; rel=b[k-1] in (0xe8,0xe9) or (k>1 and b[k-2]==0x0f and 0x80<=b[k-1]<0x90)
        t=(int(a,16)+k+4+v if rel else v)-add; M[a].setdefault(s,set()).add('%08x'%(t&0xffffffff))
    return M[a]
G={}
for q in H:
    if len(q)>3 and q[3]=='-' and not q[1].startswith('__eh'):
        s=own(q[0]).get(q[2],set())
        if len(s)==1: q[3]=min(s); n+=1; G.setdefault((q[1],q[2]),set()).add(q[3])
        elif s: print('several',q,s)
for q in H:
    if len(q)>3 and q[3]=='-' and len(G.get((q[1],q[2]),()))==1: q[3]=min(G[(q[1],q[2])]); n+=1
open(sys.argv[1],'w').write(''.join('\t'.join(q)+'\n' for q in H)); print(n,'filled; open:',[q[:3] for q in H if len(q)>3 and q[3]=='-' and not q[1].startswith('__eh')][:12])
for k,v in sorted(G.items()): print(*k,*v)
