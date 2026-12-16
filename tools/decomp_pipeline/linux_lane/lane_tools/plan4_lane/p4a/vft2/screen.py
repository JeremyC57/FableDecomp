# screen.py VFT... : per vftable, slots whose bindings carry no virtual member spelling (a stand-in owner) -> the vftable cannot read OK without a slot port
import sys,os,re,glob,collections
W=os.environ['W']
bound=collections.defaultdict(set)
for l in open(W+'/rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: bound[q[0].lower()].add(q[1])
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: bound[q[1].lower()].add(q[0])
rt=collections.defaultdict(list)
for l in open(W+'/rebuild/manifest/rtti-vtables-full.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[1]!='vtable_va': rt[q[1]].append((int(q[2]),q[3],q[0]))
def leaves(a):
    s=set()
    for f in glob.glob(f'{W}/rebuild/src/compiled/{a[0:2]}/{a[2:4]}/*_{a}.cpp'):
        m=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read())
        if m: s.add(m.group(1))
    return s
virt=re.compile(r'^\?[^?@][^@]*@.*@@[UME][AB]E')  # member function, virtual access code
for v in sys.argv[1:]:
    bad=[];g=None
    for k,a,c in sorted(rt[v]):
        b=bound.get(a,set())|leaves(a)
        if k==0:
            g=';'.join(sorted(b))[:90]; continue
        if '__purecall' in b: continue
        if any(virt.match(x) for x in b): continue
        bad.append('%d:%s:%s'%(k,a,';'.join(sorted(b))[:80] or 'UNBOUND'))
    print(v,len(rt[v]),'slot0='+str(g),'STANDIN_SLOTS=%d'%len(bad),' | '.join(bad))
