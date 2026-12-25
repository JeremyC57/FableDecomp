# basehdr.py KIT FOLDER BASEFOLDER HEADER...: headers that are new in an earlier kit (BASEFOLDER) and changed by this one: their diff goes to the end of k/KIT.patch (trial state, until the earlier kit stands in origin)
import os,sys,difflib
L=os.environ['L']; K,F,B=sys.argv[1:4]; p=L+'/k/%s.patch'%K; t=open(p,newline='').read()
for h in sys.argv[4:]:
    r='rebuild/include/'+h
    if 'b/'+r+'\n' in t: print('there already',h); continue
    o,n=[open(L+'/v12/%s/inc/%s'%(x,h),newline='').read().splitlines(1) for x in (B,F)]
    t+='diff --git a/%s b/%s\n'%(r,r)+''.join(difflib.unified_diff(o,n,'a/'+r,'b/'+r)); print('added',h)
open(p,'w',newline='').write(t)
