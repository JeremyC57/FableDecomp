"""mk1.py: rows.tsv (address, source, toolset, flags), self.tsv, pdb tables: the parts that need no object"""
import os,sys,glob,re
S=os.environ['S']; W=S+'/wt_gen'; LT=os.environ['LT']; sys.path[:0]=[LT+'/naming_batch',LT+'/coordinator']
os.chdir(W); import census_pairs as CP
ent=CP.catalog('.'); o=open(S+'/lanes/LK2/lp4/rows.tsv','w')
for a,e in sorted(ent.items()): o.write('\t'.join([a,e.get('Source') or '',e.get('Compiler') or '','/O2 '*0+(e.get('CompilerFlags') or ''),''])+'\n')
slf={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    c=l.rstrip('\n').split('\t')
    if len(c)>1 and re.fullmatch('0[01][0-9a-f]{6}',c[0]): slf.setdefault(c[0],c[1])
n=0
for a,e in ent.items():
    if a in slf or not e.get('Source'): continue
    try: m=re.search(r'^// Leaf:\s*(\S+)',open('rebuild/src/compiled/'+e['Source'],errors='replace').read(9000),re.M)
    except OSError: continue
    if m and m[1][0] in '?_@': slf[a]=m[1]; n+=1
open(S+'/lanes/LK2/lp4/self.tsv','w').write(''.join(f'{a}\t{s}\n' for a,s in sorted(slf.items()))); print(len(ent),'rows',len(slf),'names',n,'from Leaf lines')
