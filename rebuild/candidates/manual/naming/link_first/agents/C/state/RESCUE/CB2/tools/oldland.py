"""oldland.py : over my landed kits (RENAME.tsv, RENAMED.tsv in codex_review/kits or in the repo's agents/C/kits), the old names that reloc_bindings.tsv still binds at the kit's address at HEAD of wt_cb2_g
while no landed object binds or defines them (census/cache pairs and self names). Only a list; reads only."""
import sys,os,re,glob,collections
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; T=S+'/wt_cb2_g'
sys.path.insert(0,T+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch')
import census_pairs as CP
rd=lambda p:[l.split('\t') for l in open(p,encoding='utf-8',errors='replace').read().splitlines()] if os.path.exists(p) else []
P,miss=CP.pairs(T,S+'/census/cache'); B=CP.binders(P); byname=collections.defaultdict(set)
for (x,t),v in B.items(): byname[x]|=v
selfn=collections.defaultdict(set)
for a,v in P.items():
    if a.endswith('#self') and v: selfn[v].add(a[:-5])
tab={(q[0],q[1].lower()):q[2] for q in rd(T+'/rebuild/oracles/reloc_bindings.tsv')[1:] if len(q)>2}
kits={}
for base in (T+'/rebuild/candidates/manual/naming/link_first/agents/C/kits',S+'/codex_review/kits'):
    for d in glob.glob(base+'/C_*'):
        if os.path.exists(d+'/RENAME.tsv'): kits.setdefault(os.path.basename(d),d)
mine={os.path.basename(d) for d in glob.glob(L+'/r/*')}; seen={}; n=0
log=open(T+'/.git').read() if os.path.isfile(T+'/.git') else ''
for k in sorted(kits):
    old=set()
    for q in rd(kits[k]+'/RENAME.tsv')[1:]:
        if len(q)<4 or q[0]==q[1]: continue
        m=re.search(r'reference to 0x([0-9A-Fa-f]{8})',q[3]); old.add((q[0],(m.group(1) if m else q[2]).lower()))
    for q in rd(kits[k]+'/RENAMED.tsv')[1:]:
        if len(q)>1: old.add((q[0],q[1].lower()))
    still=[o for o in old if o in tab]; dead=[(x,t) for x,t in still if not B.get((x,t)) and P.get(t+'#self')!=x]
    print('KIT %-24s %-5s old %4d still bound %3d, no object binds %3d'%(k,'mine' if k in mine else 'other',len(old),len(still),len(dead)))
    for x,t in sorted(dead):
        w=tab[(x,t)]; seen[(x,t)]=k; print('   DEAD',t,x[:170],'witness',w,'| used for another address by',' '.join(sorted(byname.get(x,())))[:60] or '-','| defined by',' '.join(sorted(selfn.get(x,())))[:40] or '-')
print('OLDLAND kits %d census misses %d dead lines %d'%(len(kits),len(miss),len(seen)))
