"""count.py : functions of the landed objects that no address of Fable.exe has: free functions in the global namespace (helpers of the source), from the symbol cache of orphan_check.py (newest entry of each landed row).
-> helpers.tsv: row, helper, number of landed objects with this name, places in the row's text, self name"""
import os,re,sys,glob,collections; W=os.environ['W'].rstrip('/')+'/'; S=os.environ['S']; O=os.environ['L']+'/helpers/'
S1={}; 
for l in open(W+'rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: S1[q[0]]=q[1]
known=set(S1.values())|{l.split('\t')[0] for l in open(W+'rebuild/oracles/reloc_bindings.tsv')}
pdb=set()
for f in ('fablewin_obj_functions.tsv','egor_obj_functions.tsv'):
    for l in open(W+'ghidra_out/'+f,encoding='latin1'):
        q=l.rstrip('\r\n').split('\t')
        if len(q)>6: pdb.add(q[6])
cat={}; t=open(W+'rebuild/build_candidates.ps1',errors='replace').read()
for m in re.finditer(r"Address = '([0-9a-f]{8})'(.*?)\n    }",t,re.S):
    s=re.search(r"Source = '([^']+)'",m[2]); cat[m[1]]=s[1] if s else ''
E={}
for e in os.scandir(S+'/orphan_cache'):
    a=e.name[:8]; m=e.stat().st_mtime
    if a not in E or E[a][0]<m: E[a]=(m,e.path)
H=collections.defaultdict(list); thin=0; none=0; D={}
for a,s in sorted(cat.items()):
    p=W+'rebuild/src/compiled/'+s
    if not s or not os.path.exists(p): continue
    x=open(p,errors='replace').read(); own=re.sub(r'//[^\n]*','',x)
    if re.search(r'#\s*include\s*"\.\./src/compiled/',own) and not re.search(r'[{;]',re.sub(r'#[^\n]*','',own)): thin+=1; continue
    if a not in E: none+=1; continue
    d=[l[2:].rstrip('\n') for l in open(E[a][1]) if l.startswith('D\t')]; D[a]=set(d)
    for n in d:
        m=re.match(r'\?(\w+)@@Y',n)
        if m and n not in known and n not in pdb: H[n].append(a)
print('landed files with a text of their own',len(D),'| thin rows',thin,'| without a cache entry',none); R={a for v in H.values() for a in v}; print('helper names',len(H),'| rows with one',len(R))
c=collections.Counter(re.match(r'\?([A-Z]?[a-z]*)',n)[1] for n,v in H.items() for _ in v); print(c.most_common(60))
open(O+'helpers.tsv','w').write(''.join('%s\t%s\t%d\t%s\t%s\n'%(a,n,len(v),cat[a],S1.get(a,'')) for n,v in H.items() for a in v))
import pickle; pickle.dump((D,cat,S1),open(O+'d.pkl','wb'))
