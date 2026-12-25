"""npr.py KIT... : rows whose text is not a plain rename (the patch adds a shared header or drops a local class) and that r/KIT/readme.txt does not name"""
import re,sys,os,glob
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/'
for K in sys.argv[1:]:
    R=f'{L}r/{K}/'; t=open(R+'readme.txt').read(); n=m2=0; rows=set(open(R+'all.txt').read().split())
    src=R+('patch.final' if os.path.exists(R+'patch.final') else 'ktest.patch' if os.path.exists(R+'ktest.patch') else 'patch')
    for h in re.split(r'(?m)^diff --git ',open(src,errors='replace').read())[1:]:
        m=re.search(r'_([0-9a-f]{8})\.cpp$',h.split('\n')[0])
        if not m or m[1] not in rows: continue
        old=set(re.findall(r'(?m)^-#include "([^"]+)"',h)); inc=[i for i in re.findall(r'(?m)^\+#include "([^"]+)"',h) if i not in old]
        cl=re.findall(r'(?m)^-\s*(?:class|struct) (\w+)[^;]*$',h); ad=re.findall(r'(?m)^\+\s*(?:class|struct) (\w+)[^;]*$',h)
        if inc or set(cl)-set(ad):
            n+=1
            if '0x'+m[1].upper() not in t: m2+=1; print(m[1],inc,'-',cl,'+',ad)
    print('==',K,os.path.basename(src),'not plain',n,'not named in the README',m2)
