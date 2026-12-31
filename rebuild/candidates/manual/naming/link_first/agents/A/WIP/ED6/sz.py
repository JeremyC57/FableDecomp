import sys; ARGS_=sys.argv[1:]; sys.path.insert(0,'.'); sys.argv=['x']
from chk import *
N=new(ARGS_[0],[ARGS_[1]])[ARGS_[1]]
for s in ARGS_[2:]:
    f=func(N,s)
    print(ARGS_[0],s,len(f[0]) if f else None,[z for o,t,z in f[1]] if f else '')
