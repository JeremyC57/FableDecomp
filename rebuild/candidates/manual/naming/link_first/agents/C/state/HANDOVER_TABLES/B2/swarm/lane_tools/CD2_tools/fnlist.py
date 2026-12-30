# fnlist.py: step 1 of ED3's list: rows with group F_FUNCTIONS and no header: old name, new name, PDB lists that have the new one, callers bound to the old name; output $L/uc/fn1.tsv
import os,re,collections
L=os.environ['L'];RS=os.environ['RS'];os.chdir(os.environ['W'])
rows=[l.split('\t') for l in open(L+'/uc/ed3.tsv').read().splitlines()]; F={r[0] for r in rows if 'F_FUNCTIONS' in r[2]}; H={r[0]:r[5] for r in rows}
done=set('004d959d 004db03c 0073b110 0073b120 007710f0 007b7a70 008b8900'.split())
SF=dict(l.split('\t')[:2] for l in open('rebuild/oracles/self_symbols.tsv')); B=collections.defaultdict(set)
for l in open('rebuild/oracles/reloc_bindings.tsv'):
    c=l.rstrip('\n').split('\t')
    if len(c)>2: B[c[1]].add((c[0],c[2]))
G={k:set(re.findall(r'[?_][^\t\n]*',open('ghidra_out/'+k+'.tsv',errors='replace').read())) for k in('egor_pdb_names','egor_obj_functions','fablewin_pdb_names','fablewin_obj_functions')}
o=open(L+'/uc/fn1.tsv','w'); n=0
for l in open(RS+'/RS2/EDITS.tsv').read().splitlines()[1:]:
    c=l.split('\t')
    if c[0]!='F_FUNCTIONS': continue
    a=c[5]
    if a not in F or a in done: continue
    new=c[4].split(' ; ')[0]; s=SF.get(a,'?'); src=' '.join(sorted({w[:0]+k for k,v in G.items() if new in v for w in ['']})); n+=1
    o.write('\t'.join([a,c[3],new,src,s if s!=c[3] else '=',' '.join(f'{x}@{y}' for x,y in sorted(B[a])),H[a]])+'\n')
print(n)
