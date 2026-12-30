import re,os,glob,collections,sys
D='SCRATCH/lanes/CD2/nt2/'; H=set()
for f in glob.glob(D+'x/rebuild/include/engine/*.h'):
    t=re.sub(r'//[^\n]*','',open(f,encoding='latin-1').read()); H|=set(re.findall(r'^[ \t]*(?:template\s*<[^>]*>\s*)?(?:class|struct)\s+(\w+)[^;{(]*\{',t,re.M))
for d in('head','src'):
    n=0;R=set()
    for r in open(D+'rows.txt').read().split():
        t=open(D+f'{d}/{r}.cpp',encoding='latin-1').read()
        if re.search(r'^#include "\.\./src/',t,re.M): continue
        t=re.sub(r'//[^\n]*','',t); k={m for m in re.findall(r'^[ \t]*(?:template\s*<[^>]*>\s*)?(?:class|struct)\s+(\w+)[^;{(]*\{',t,re.M) if m in H}; n+=len(k); R|={r} if k else set()
    print(d,n,'classes in',len(R),'rows')
