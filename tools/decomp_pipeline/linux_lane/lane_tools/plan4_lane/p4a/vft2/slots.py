# slots.py VFTADDR [...] : retail slots of a vftable (rtti-vtables-full.tsv) with the bound names (self_symbols / reloc_bindings / Leaf) or PDB names
import sys,os,re,glob,collections
W=os.environ['W']
bound=collections.defaultdict(set)
for l in open(W+'/rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: bound[q[0].lower()].add(q[1])
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: bound[q[1].lower()].add(q[0])
pdb=collections.defaultdict(set)
G=W+'/ghidra_out/'
for k,f in (('Ego_r','egor_pdb_names.tsv'),('FableWin','fablewin_pdb_names.tsv')):
    for l in open(G+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and re.match(r'^(0x)?[0-9a-fA-F]{8}$',q[0]): pass
rt=collections.defaultdict(list)
for l in open(W+'/rebuild/manifest/rtti-vtables-full.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[1]!='vtable_va': rt[q[1]].append((int(q[2]),q[3],q[0]))
def leaves(a):
    s=set()
    for f in glob.glob(f'{W}/rebuild/src/compiled/{a[0:2]}/{a[2:4]}/*_{a}.cpp'):
        m=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read())
        if m: s.add(m.group(1))
        s.add('FILE:'+os.path.basename(f))
    return s
for v in sys.argv[1:]:
    print('==',v)
    for k,a,c in sorted(rt[v]):
        b=bound.get(a,set())|leaves(a)
        print(' %2d %s %s'%(k,a,' | '.join(sorted(b))[:300] if b else 'UNBOUND'))
