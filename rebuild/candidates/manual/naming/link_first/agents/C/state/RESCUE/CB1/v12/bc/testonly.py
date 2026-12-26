# testonly.py: puts the test changes of rows the kit does not edit into the kit's patch (base text: the last base kit's test, else HEAD's)
import os,subprocess,difflib,re
L=os.environ['L']; K='C_BANK_CLASS_1'; W=os.environ['W']
p=L+'/k/%s.patch'%K; t=open(p,encoding='latin-1',newline='').read()
fs=subprocess.run(['git','-C',W,'ls-tree','-r','--name-only','origin/FullDecomp-C','rebuild/tests'],capture_output=True,text=True).stdout.split()
for a in ('00c08b80','00c08c50','00c09270','01213c1a'):
    f=[x for x in fs if x.endswith(a+'_test.cpp')][0]
    if '+++ b/'+f in t: print(a,'in the patch'); continue
    b=None
    for d in ('ev','am'):
        q=L+'/v12/%s/test/%s.cpp'%(d,a)
        if os.path.exists(q): b=open(q,encoding='latin-1',newline='').read()
    if b is None: b=subprocess.run(['git','-C',W,'show','origin/FullDecomp-C:'+f],capture_output=True).stdout.decode('latin-1')
    n=open(L+'/v12/bc/test/%s.cpp'%a,encoding='latin-1',newline='').read()
    d=list(difflib.unified_diff(b.splitlines(1),n.splitlines(1),'a/'+f,'b/'+f))
    t=t.rstrip('\n')+'\ndiff --git a/%s b/%s\n'%(f,f)+''.join(d); print(a,'added',len(d))
open(p,'w',encoding='latin-1',newline='').write(t)
