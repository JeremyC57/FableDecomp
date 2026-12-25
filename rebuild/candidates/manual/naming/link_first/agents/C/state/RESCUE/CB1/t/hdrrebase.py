"""hdrrebase.py KIT FOLDER FOLDER_OF_BASE... : for every header both edit (FOLDER/inc), KIT.patch's part becomes the difference from the last base folder's text; prints lines of the base text that KIT's text lacks"""
import os,re,sys,difflib
L=os.environ['L']; K,F=sys.argv[1:3]; p=L+'/k/%s.patch'%K; parts=re.split(r'(?m)^(?=diff --git )',open(p,newline='').read())
for i,x in enumerate(parts):
    m=re.match(r'diff --git a/rebuild/include/(\S+) ',x)
    if not m: continue
    b=[B for B in sys.argv[3:] if os.path.exists(L+'/v12/%s/inc/%s'%(B,m[1]))]
    if not b: continue
    o=open(L+'/v12/%s/inc/%s'%(b[-1],m[1]),newline='').read().splitlines(1); n=open(L+'/v12/%s/inc/%s'%(F,m[1]),newline='').read().splitlines(1); r='rebuild/include/'+m[1]
    d=list(difflib.unified_diff(o,n,'a/'+r,'b/'+r)); print(m[1],'base',b,'minus',[l[:140] for l in d[2:] if l[0]=='-'],'plus',sum(l[0]=='+' for l in d[2:]))
    parts[i]='diff --git a/%s b/%s\n'%(r,r)+''.join(d) if d else ''
open(p,'w',newline='').write(''.join(parts))
