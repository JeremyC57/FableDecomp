"""readme_sm.py: README of C_SOUNDMGR_1 from its lists; @@TABLES@@ and the check results are filled after the checks"""
import os,re,glob,subprocess
L=os.environ['L']; D=L+'/v12/sm/'; K='C_SOUNDMGR_1'
A=open(L+'/v12/%s.lst'%K).read().split(); HD=[l.rstrip('\n').split('\t') for l in open(L+f'/k/{K}/HAND.tsv')][1:]; own={q[0]:(q[1],q[2]) for q in HD if q[0]==q[3]}
joined=sorted(set(q[0] for q in HD if q[0]!='owner')-set(A)); X=lambda a:'0x'+a.upper(); src={a:open(D+'src/%s.cpp'%a).read() for a in A}
thin=[a for a in A if re.search(r'#include "\.\./src/compiled/',src[a])]
DE={q[1]:q for q in (l.rstrip('\n').split('\t') for l in open(L+f'/k/{K}/DESCRIPTIVE.tsv')) if len(q)>4}
B={'one-source:anniv360-publics':'Anniversary, one source','style':'descriptive','best-evidence:pdb-type-record+vtable-slot':'slot name of the base class in both PDBs','best-evidence:rtti+ctor-shape':'RTTI class name, constructor','best-evidence:rtti+vtable-slot':'RTTI class name, destructor'}
def und(s):
    r=subprocess.run(['python3','-c','import sys;print(sys.argv[1])',s],capture_output=True,text=True).stdout.strip(); return '`%s`'%r
rows=[]
for a in A:
    if a not in own or own[a][0]==own[a][1]: continue
    n=own[a][1]
    m=re.match(r'\?\?(?:[01]|_G)(\w+)@(LHA@)?@',n) or re.match(r'\?\w+@(\w+)@(LHA@)?@',n)
    c=('LHA::' if m[2] else '')+m[1] if m else 'std::'
    b=B.get(DE[a][3],DE[a][3]) if a in DE else ('RTTI class name, deleting destructor' if m and n.startswith('??_G') and not m[2] else 'STLport template name' if not m else 'both PDBs')
    rows.append((c,a,n,b))
nm='\n'.join('| %s | `%s` | %s | %s |'%(c,n,X(a),b) for c,a,n,b in sorted(rows))
J=('It has %d rows with the %d unwind rows that join the build unedited, because they include a changed source: %s.'%(len(A)+len(joined),len(joined),', '.join(X(a) for a in joined))) if joined else ''
tab=subprocess.run(['python3',L+'/v12/ui/tabsum.py',L+f'/v12/kt/{K}.tabs.txt',L+f'/k/{K}/HAND.tsv','md'],capture_output=True,text=True).stdout.strip()
t=open(D+'readme.tpl').read()
F=dict(NALL=len(A)+len(joined),NROWS=len(A),NTHIN=len(thin),JOINTXT=J,NAMES=nm,TABLES=tab)
for k,v in F.items(): t=t.replace('@@%s@@'%k,str(v))
open(L+f'/k/{K}.README.md','w').write(t); print(len(t),len(A),len(joined),len(thin),sorted(set(re.findall('@@[A-Z0-9]+@@',t))))
