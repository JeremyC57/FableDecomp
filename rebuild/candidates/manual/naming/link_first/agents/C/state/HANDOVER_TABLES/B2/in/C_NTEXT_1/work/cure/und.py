import sys,struct; sys.dont_write_bytecode=True; S='SCRATCH'; sys.path.insert(0,S+'/lanes/CB3/in/C_NEWROWS_1/control'); import fill_bytes as F
from capstone import *
for o in sys.argv[1:]:
    d,sec,sy=F.read(o); ps=struct.unpack_from('<I',d,8)[0]; print('==',o); print('\n'.join('  U '+x[0] for i,x in sorted(sy.items()) if x[2]==0 and d[ps+18*i+16]==2))
