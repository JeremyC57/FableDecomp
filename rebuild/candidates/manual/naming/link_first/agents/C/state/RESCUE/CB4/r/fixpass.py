"""fixpass.py : every new test in in/*/tests prints the PassPattern of the catalog entry (run from wt_coord); prints what it changed"""
import re,glob
PS=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/'
for f in sorted(glob.glob(L+'*/tests/**/*_test.cpp',recursive=True)):
    a=f[-17:-9]; i=PS.find("Address = '%s'"%a)
    if i<0: continue
    b=PS[i:]; b=b[:b.index('    }')]; m=re.search(r"\bPassPattern = '([^']*)'",b); p=m[1] if m else ''; t=open(f).read()
    if not p or re.search(p,'\n'.join(re.findall(r'"([^"\n]*)"',t)).replace('\\n','')): continue
    q=[x for x in re.findall(r'"([^"\n]*)\\n"',t) if 'PASS' in x or x.startswith('OK')]
    if len(set(q))!=1 or re.search(r'[\\.*+?()\[\]]',p): print('HAND',f,p,q); continue
    t=t.replace('"'+q[0]+'\\n"','"'+p+'\\n"'); t=t.replace('#include <cstdio>','// The pass text is the PassPattern of the catalog entry.\n#include <cstdio>',1); open(f,'w').write(t); print('fixed',f[len(L):],p)
