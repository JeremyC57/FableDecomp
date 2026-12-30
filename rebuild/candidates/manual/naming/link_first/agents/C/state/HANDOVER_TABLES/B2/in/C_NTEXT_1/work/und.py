"""und.py OBJDIR ROW..: undefined symbols that the own function calls, in order of its relocations"""
import sys,re,struct; sys.dont_write_bytecode=True; sys.path.insert(0,'SCRATCH/lanes/CB3/in/C_NEWROWS_1/control'); import fill_bytes as F
D=sys.argv[1]
for r in sys.argv[2:]:
    lf=re.search(r'^// Leaf: *(\S+)',open('SCRATCH/lanes/CB3/nx1/v/%s.cpp'%r).read(),re.M)[1]
    import glob; d,sec,sy=F.read(glob.glob('%s/%s*.obj'%(D,r))[0]); n=[x[2] for x in sy.values() if x[0]==lf and x[2]>0][0]; h=sec[n-1]
    out=[]
    for k in range(h[7]):
        a,i,t=struct.unpack_from('<IIH',d,h[5]+10*k); s=sy[i]; q=(s[0],'' if s[2]==0 else ' [here]')
        if q not in out: out.append(q)
    print('##',r); [print('   ',a+b) for a,b in out]
