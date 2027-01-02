# mkinput.py : HAND.tsv, SELF.tsv, MODEL.tsv, rows.lst, KIT.tsv extra/DESCRIPTIVE.tsv and extra/MANIFEST_RELABEL.tsv of a kit from src.py (LEAF), the head's self_symbols.tsv or // Leaf: line, and notes.py (MODEL, BASIS, CALLERS)
import os,sys,glob,re
K=os.environ['K'].rstrip('/')+'/'; sys.path.insert(0,K); from src import LEAF; import notes as N
os.chdir(os.environ['W']); self={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if '\t' in l}; old={}
for a in LEAF:
    o=self.get(a) or ''
    if not o.startswith('?'): o=re.search(r'^// Leaf: (\S+)',open(glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0]).read(),re.M).group(1)
    old[a]=o
kit=os.path.basename(K[:-1]).replace('kit_',''); os.makedirs(K+'extra',exist_ok=True)
I=getattr(N,'IDENT',{}); H=[(a,old[a],LEAF[a],a) for a in LEAF if old[a]!=LEAF[a] and a not in I]+[(c,old[t],LEAF[t],t) for c,t in N.CALLERS]
if os.path.exists(K+'pairs.tsv'): H+=[tuple(l.rstrip('\n').split('\t')) for l in open(K+'pairs.tsv')]   # pairs.py: the callees whose name changes
H+=[(a,I[a][0],I[a][0],a) for a in I]   # rows that keep their name and get a new line in self_symbols.tsv (old == new; the builder takes the row only when its source or test changes)
open(K+'HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(h)+'\n' for h in H)); open(K+'SELF.tsv','w').write(''.join('%s\t%s\n'%x for x in LEAF.items())); open(K+'rows.lst','w').write('\n'.join(dict.fromkeys([*LEAF,*I]))+'\n')
assert set(N.MODEL)==set(LEAF),set(LEAF)^set(N.MODEL); open(K+'MODEL.tsv','w').write('row\tedit\n'+''.join('%s\t%s\n'%(a,N.MODEL[a]) for a in LEAF)+''.join('%s\t%s\n'%(a,I[a][1]) for a in I if a not in LEAF)); open(K+kit+'.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
have={l.split('\t')[0] for l in open('rebuild/oracles/descriptive_names.tsv')}
open(K+'extra/DESCRIPTIVE.tsv','w').write('action\taddress\tsymbol\tbasis\tnote\n'+''.join('%s\t%s\t%s\t%s\t%s%s\n'%('replace' if a in have else 'add',a,LEAF[a],b,n,'; was:'+old[a] if old[a]!=LEAF[a] else '') for a,(b,n) in N.BASIS.items()))
fn={l.split('\t')[0]:l.split('\t') for l in open('rebuild/manifest/functions.tsv')}; R=getattr(N,'RELABEL',{})
if R: open(K+'extra/MANIFEST_RELABEL.tsv','w').write('address\tmodule\tname\tmanifest_name_now\tmanifest_module_now\n'+''.join('\t'.join([a,*R[a],*fn[a][1:3]])+'\n' for a in R))
for h in H: print(*h)
E=getattr(N,'EXTRA',{})   # rows that only get another comment line: in the kit by their changed file, no name line
if E: open(K+'MODEL.tsv','a').write(''.join('%s\t%s\n'%x for x in E.items())); open(K+'rows.lst','a').write(''.join(a+'\n' for a in E))
