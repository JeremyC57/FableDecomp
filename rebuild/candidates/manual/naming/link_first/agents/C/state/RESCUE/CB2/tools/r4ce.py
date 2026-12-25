"""r4ce.py KIT TREE : CATALOG_EDITS.tsv of a R4 kit from blocks/COMPILER_FLAGS.tsv, old value from TREE's catalog; and DESCRIPTIVE.tsv from blocks/DESCRIPTIVE_NAMES.tsv"""
import sys,os,re
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; K,T=sys.argv[1:]; rows=set(open(f'{L}/r/{K}/all.txt').read().split()); X=f'{L}/extra/{K}'; os.makedirs(X,exist_ok=True)
b=open(T+'/rebuild/build_candidates.ps1','rb').read(); out=[]
for l in open(S+'/r2/R4/blocks/COMPILER_FLAGS.tsv').read().splitlines()[1:]:
    a,f=l.split('\t')[:2]
    if a not in rows: continue
    i=b.index(b"Address = '%s'"%a.encode()); e=b.index(b'\n    }',i); m=re.search(rb"\r?\n        CompilerFlags = '([^']*)'",b[i:e]); o=m.group(1).decode() if m else '-'
    if o!=f: out.append((a,'CompilerFlags',o,f))
p=X+'/CATALOG_EDITS.tsv'
if out: open(p,'w').write('address\tfield\told\tnew\n'+''.join('\t'.join(q)+'\n' for q in out))
elif os.path.exists(p): os.remove(p)
D=[l.split('\t') for l in open(S+'/r2/R4/blocks/DESCRIPTIVE_NAMES.tsv').read().splitlines()[1:]]; D=[q for q in D if q[0] in rows]
open(f'{L}/r/{K}/desc_r4.tsv','w').write(''.join('\t'.join(['add']+q)+'\n' for q in D)); print('flags',len(out),'descriptive',len(D))
