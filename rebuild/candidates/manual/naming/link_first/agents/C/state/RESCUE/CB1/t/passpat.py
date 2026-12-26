"""passpat.py KIT TREE: every row of pm/pt_KIT.lst: does its test in TREE (the kit applied) hold the pass text that the catalog will have (kit's =pattern lines of k/KIT.spec.tsv, else the catalog's)? Expected 0."""
import glob,os,re,sys
L=os.environ['L']; K,T=sys.argv[1:]; t=open(T+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read().replace('\r',''); sp={}; n=0
for l in open(L+'/k/%s.spec.tsv'%K):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[1]=='=pattern': sp[q[0]]=q[3]
for r in open(L+'/pm/pt_%s.lst'%K).read().split():
    i=t.find("Address = '%s'"%r); b=t[i:t.index('\n    }',i)]; m=re.search(r"PassPattern = '((?:[^']|'')*)'",b); s=re.search(r"TestSource = '([^']*)'",b); p=sp.get(r,m[1].replace("''","'") if m else ''); f=T+'/rebuild/tests/'+s[1] if s else ''
    if not p or not os.path.exists(f): print(r,'no pattern or no test',p,f[-60:]); continue
    x=open(f,encoding='latin-1').read()
    for inc in re.findall(r'#include "((?:\.\./)?tests/[^"]+|[^"/]+_test\.cpp)"',x): 
        g=os.path.join(os.path.dirname(f),inc)
        if os.path.exists(g): x+=open(g,encoding='latin-1').read()
    if p not in x and p.replace('\\','') not in x: n+=1; print(r,'expected',repr(p),'not in the test; it prints',re.findall(r'printf\("([^"]*(?:OK|PASS)[^"]*)"',x)[:3])
print(K,'tests without their pass text',n,'changed patterns',len(sp))
