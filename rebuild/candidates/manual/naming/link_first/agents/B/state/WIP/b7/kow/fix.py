import os,shutil
K='/opt/fable_lane/p9_b7/kow/'; shutil.copy(K+'ALLCOPIES.txt',OUT+'/logs/ALLCOPIES.txt')
# rows edited without a respelt symbol (HAND.tsv has the name twice): not a retired spelling for step 3b
p=OUT+'/RENAME.tsv'; L=open(p).read().split('\n'); M=[l for i,l in enumerate(L) if i==0 or len(l.split('\t'))<2 or l.split('\t')[0]!=l.split('\t')[1]]; print('RENAME identity lines dropped',len(L)-len(M)); open(p,'w').write('\n'.join(M))
SAME=[l.split('\t')[1] for l in open(K+'HAND.tsv').read().split('\n')[1:] if l and l.split('\t')[1]==l.split('\t')[2]]
p=OUT+'/RENAMED.tsv'; L=open(p).read().split('\n'); M=[l for l in L if l.split('\t')[0] not in SAME]; print('RENAMED identity lines dropped',len(L)-len(M)); open(p,'w').write('\n'.join(M))
import re,subprocess
W=os.environ['W']; exec(open(K+'table.py').read()); show=lambda p: subprocess.run(['git','-C',W,'show','HEAD:'+p],capture_output=True).stdout.decode('utf-8','replace')
T=[t for t in T if os.path.exists(K+'p/%s.cpp'%t[0])]
C=dict(re.findall(r"Address = '(\w{8})'\s+Module = '([^']*)'",show('rebuild/build_candidates.ps1'))); M={l.split('\t')[0]:l.split('\t')[1:3] for l in show('rebuild/manifest/functions.tsv').split('\n') if l.count('\t')>2}
LF={a:re.search(r'^// Leaf: (\S+)',open(K+'p/%s.cpp'%a).read(),re.M)[1] for a,m,n,e,d in T}
OLD={}
for l in open(K+'HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[0]==q[3]: OLD[q[0]]=q[1]; LF[q[0]]=q[2]
open(OUT+'/CATALOG_EDITS.tsv','w').write('address\tfield\told\tnew\n'+''.join('%s\tModule\t%s\t%s\n'%(a,C[a],m) for a,m,n,e,d in T if C[a]!=m))
open(OUT+'/MANIFEST_RELABEL.tsv','w').write('address\tmodule\tname\tmanifest_name_now\tmanifest_module_now\n'+''.join('%s\t%s\t%s\t%s\t%s\n'%(a,m,n,M[a][0],M[a][1]) for a,m,n,e,d in T if M[a]!=[n,m]))
open(OUT+'/LABELS.tsv','w').write('address\tname\tevidence\n'+''.join('%s\t%s::%s\t%s\n'%(a,m,n,e) for a,m,n,e,d in T))
open(OUT+'/DESCRIPTIVE.tsv','w').write('action\taddress\tsymbol\tbasis\tnote\n'+''.join('add\t%s\t%s\t%s\t%s; was the shared stand-in %s\n'%(a,LF[a],d,WHY.get(a,e+'; no PDB set lists this STLport instance'),OLD[a]) for a,m,n,e,d in T if d))
HD={q[0]:q[1] for q in (l.split('\t') for l in show('rebuild/oracles/descriptive_names.tsv').split('\n') if l)}
assert not [t for t in T if t[0] in HD],'a descriptive line exists at HEAD'
s=open(OUT+'/CATALOG_EDITS.tsv').read()+''.join('%s\tCompilerFlags\t-\t%s\n'%tuple(l.split('\t')) for l in open(K+'flags.tsv').read().split('\n') if l); open(OUT+'/CATALOG_EDITS.tsv','w').write(s)
shutil.copy(K+'VT_GONE.tsv',OUT+'/VT_GONE.tsv')
