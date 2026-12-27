"""joinrows.py KIT...: thin rows at HEAD (cwd's tree) that include a row source which KIT.patch changes and that the patch does not hold: the build takes them in ("joins the kit"); their tests must be tried before the build"""
import os,re,sys,subprocess
L=os.environ['L']; r=subprocess.run(['git','grep','-n','#include "../src/compiled/','--','rebuild/src/compiled'],capture_output=True,text=True,errors='replace').stdout
inc={}
for l in r.split('\n'):
    m=re.match(r'(\S+?):\d+:.*#include "\.\./(src/compiled/[^"]+)"',l)
    if m: inc.setdefault('rebuild/'+m[2],set()).add(m[1])
for k in sys.argv[1:]:
    F=set(re.findall(r'(?m)^diff --git a/(\S+) ',open(L+'/k/%s.patch'%k,errors='replace').read())); todo=list(F); J=set()
    while todo:
        for g in inc.get(todo.pop(),()):
            if g not in F and g not in J: J.add(g); todo.append(g)
    J={g[-12:-4] for g in J}; print(k,len(J),' '.join(sorted(J)))
