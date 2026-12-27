import os,sys,re
L=os.environ['L']+'/'; sys.path[:0]=[L+'v12/tb',L+'t']; import slotn as N
Z=N.Z
by={}
for k,v in Z.cls.items():
    if 0 in v: by[re.sub(r'^\.\?A[VU]','',k)]=v[0]
base=Z.slots(by['CTCBase@@'])
for c in sys.argv[1:]:
    t=by.get(c+'@@'); 
    if not t: print(c,'no table'); continue
    e=Z.slots(t); print('==',c,'%08x'%t,len(e))
    for i,x in enumerate(e):
        if i>=len(base) or x!=base[i]: print('   %2d %08x %s'%(i,x,(N.leaf('%08x'%x) or '-')[:120]))
