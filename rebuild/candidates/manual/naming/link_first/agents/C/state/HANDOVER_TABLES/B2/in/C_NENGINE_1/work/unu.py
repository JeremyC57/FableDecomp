import sys,struct,re
X='SCRATCH/lanes/CB3/ne1/'
sys.path.insert(0,'SCRATCH/lanes/CB3/in/C_NEWROWS_1/control');import fill_bytes as F
def fn(o,n):
    d,sec,sy=F.read(o)
    for c in sy.values():
        if c[0]==n and c[2]>0:
            h=sec[c[2]-1];b=bytearray(d[h[4]:h[4]+h[3]]);rel=[(struct.unpack_from('<I',d,h[5]+10*k)[0],sy[struct.unpack_from('<I',d,h[5]+10*k+4)[0]][0]) for k in range(h[7])]
            return bytes(b),rel
for l in open(X+'uk_n.txt'):
    q=l.rstrip('\n').split('\t')
    if len(q)<7 or q[4]!='unused' or 'DIFF' not in q[5]:continue
    if q[1] in('0065d5a0','0065d507','0065d533','0065da6b') and q[2]=='5':continue
    a,b=fn(X+'obj/h/%s.obj'%q[0],q[6]),fn(X+'obj/n/%s.obj'%q[0],q[6])
    print(q[0],q[1],q[6][:60],'HEAD none' if a is None else 'same as HEAD' if a==b else 'HEAD %d bytes, kit %d'%(len(a[0]),len(b[0])))
