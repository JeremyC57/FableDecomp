# freed.py DIR...: MB that removing DIR (all together) really frees: only inodes whose every hard link lies inside
import os,sys
from collections import Counter
def scan(d):
    c={};
    for p,ds,fs in os.walk(d):
        for f in fs:
            s=os.lstat(os.path.join(p,f)); k=(s.st_dev,s.st_ino); c.setdefault(k,[0,s.st_nlink,s.st_blocks*512]); c[k][0]+=1
    return c
T={}
for d in sys.argv[1:]:
    c=scan(d) if os.path.isdir(d) else {}; print('%7.0f MB freed %7.0f MB size  %s'%(sum(v[2] for v in c.values() if v[0]==v[1])/1e6,sum(v[2] for v in c.values())/1e6,d))
    for k,v in c.items(): T.setdefault(k,[0,v[1],v[2]]); T[k][0]+=v[0]
print('%7.0f MB freed all together'%(sum(v[2] for v in T.values() if v[0]==v[1])/1e6))
