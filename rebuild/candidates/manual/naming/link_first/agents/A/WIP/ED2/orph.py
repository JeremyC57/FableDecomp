"""orph.py KIT : gate step 3d by reading (the rule of kit/orphan_check.py, from the shared orphan cache; writes nothing). A name that HEAD's self_symbols or reloc_bindings give an address, that no
table gives one after the kit and that is no landed row's Leaf line, is removed; every landed row outside the kit whose newest object defines or uses it is an orphan (the gate clears one only by nohome_copies.tsv)."""
import os,sys,glob,re
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; K=os.environ['KITS']+'/'+sys.argv[1]; rd=lambda p:[l.split('\t') for l in open(p,encoding='utf-8',errors='replace').read().splitlines()]
rows=set(open(K+'/rows.txt').read().lower().split()); B={(q[0],q[1]) for q in rd('rebuild/oracles/reloc_bindings.tsv') if len(q)>1}; M={q[0]:q[1] for q in rd('rebuild/oracles/self_symbols.tsv') if len(q)>1}
B2=set(B); M2=dict(M); M2.update({q[0]:q[1] for q in rd(K+'/SELF_SYMBOLS.tsv')[1:] if len(q)>1})
for q in rd(K+'/TABLE_CHANGES.tsv')[1:]:
    if q[0]=='delete': B2.discard((q[1],q[2]))
    elif q[0]=='add': B2.add((q[1],q[2]))
    elif q[0]=='replace': a,b=q[1].split(' -> '); B2.discard((a,q[2])); B2.add((b,q[2]))
gone=({s for s,_ in B}|set(M.values()))-{s for s,_ in B2}-set(M2.values()); leaf=set()
for f in glob.glob('rebuild/src/compiled/*/*/*.cpp'):
    if f[-12:-4] in rows: continue
    m=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read()); leaf.add(m[1]) if m and m[1] in gone else 0
print(len(gone),'names lose their address,',len(gone&leaf),'of them live on as a Leaf line'); gone-=leaf; N={}
for e in os.scandir(S+'/orphan_cache'):
    a=e.name[:8]; m=e.stat().st_mtime
    if a not in N or N[a][0]<m: N[a]=(m,e.path)
bad=0
for a,(m,p) in sorted(N.items()):
    if a in rows: continue
    for l in open(p,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and q[1] in gone: bad+=1; print('  ORPHAN',a,{'D':'defines','U':'uses'}.get(q[0],q[0]),q[1])
print(len(N),'rows read; orphans:',bad)
