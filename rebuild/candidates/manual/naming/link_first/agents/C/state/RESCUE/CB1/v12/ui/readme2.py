import os,re,subprocess,collections
L=os.environ['L']; D=L+'/v12/ui/'
R=open(L+'/v12/C_UITABLES_2.lst').read().split()
cls={l.split('\t')[0]:l.split('\t')[1] for l in open(D+'rows.tsv') if '\t' in l}
unit=collections.OrderedDict()
for a in R:
    m=re.search(r'^#include "\.\./src/compiled/\S+_([0-9a-f]{8})\.cpp"',open(D+'src/%s.cpp'%a,encoding='latin-1').read(),re.M)
    if m: unit.setdefault(m[1],[]).append(a)
H=lambda a:'0x'+a.upper()
order=list(dict.fromkeys(cls[a] for a in R)); T='| Class | Table | Rows | Slots before | Wrong before | Slots now | Wrong now |\n|---|---|---|---|---|---|---|\n'
out=subprocess.run(['python3',D+'tabsum.py',D+'try/tabs2.txt',L+'/k/C_UITABLES_2/HAND.tsv','md'],capture_output=True,text=True).stdout
for l in out.split('\n'):
    if 'CEnginePrimitiveHandle' in l or not l.startswith('|'): continue
    T+=l.replace('| C','| C',1)+'\n'
thin='\n'.join('  - of %s (%s): %s'%(H(u),cls[u],' '.join(H(x) for x in v)) for u,v in unit.items())
s=open(D+'readme2.tpl').read().replace('@@TAB@@',T).replace('@@THIN@@',thin).replace('@@NTHIN@@',str(sum(map(len,unit.values())))).replace('@@ROWS@@','\n'.join('- %s: %s'%(c,' '.join(H(a) for a in R if cls[a]==c)) for c in order))
open(L+'/k/C_UITABLES_2.README.md','w').write(s); print(len(s),s.count('\n'))
