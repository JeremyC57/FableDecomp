# vtcmp.py <derived_vft> <base_vft>: slots that differ, with landed leaf / bound spelling
import sys,os
exec(open(os.environ['A']+'/tools/vtdiff.py').read().split('sv={')[0])
d=vt(int(sys.argv[1],16)); b=vt(int(sys.argv[2],16))
print('slots',len(d),'base',len(b))
for i,x in enumerate(d):
    if i>=len(b) or x!=b[i]: print(i,'%08x'%x,nm('%08x'%x))
