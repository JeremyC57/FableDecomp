import os,sys
L=os.environ['L']; sys.argv=['x',L+'/pkq']; sys.path.insert(0,L+'/tools')
import cmpcopies as C
s='?erase@?$vector@EV?$allocator@E@std@@@std@@QAEPAEPAE0@Z'
def g(p): return [v for k,v in C.sect(p).items() if k[2]==s or (isinstance(k[2],tuple) and s in k[2])]
t=g(L+'/ip2/00bebe90.new.obj')[0]
for a in '004a21f0 0047f58b 004861df 0051f480 00522530 00597228 009a3640 009ae390'.split():
    o=C.cc(a,'head'); r=g(o) if o else []
    print(a,[(x[0],'IDENTICAL' if x==t else 'other') for x in r],flush=True)
