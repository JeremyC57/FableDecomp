#!/usr/bin/env python3
# testrebase.py KIT FOLDER BASEFOLDER...: test parts of k/KIT.patch whose test a base kit changes too are written against the last base folder's text
import os,re,sys,difflib
L=os.environ['L']; K,F,*B=sys.argv[1:]; p=L+'/k/%s.patch'%K; t=open(p,encoding='latin-1',newline='').read(); out=[]
for x in re.split(r'(?m)^(?=diff --git )',t):
    m=re.match(r'diff --git a/(rebuild/tests/\S*_([0-9a-f]{8})_test\.cpp)',x)
    if m:
        f,a=m[1],m[2]; b=None; n=L+'/v12/%s/test/%s.cpp'%(F,a)
        for d in B:
            q=L+'/v12/%s/test/%s.cpp'%(d,a)
            if os.path.exists(q): b=open(q,encoding='latin-1',newline='').read(); bd=d
        if b is not None and os.path.exists(n):
            n=open(n,encoding='latin-1',newline='').read(); print(a,'base',bd,'same' if b==n else 'changed')
            if b==n: continue
            nl=lambda s: s if s.endswith('\n') else s+'\n'
            x='diff --git a/%s b/%s\n'%(f,f)+''.join(difflib.unified_diff(nl(b).splitlines(1),nl(n).splitlines(1),'a/'+f,'b/'+f))
    out.append(x)
open(p,'w',encoding='latin-1',newline='').write(''.join(out))
