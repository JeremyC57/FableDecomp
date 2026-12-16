# table.py : C7 candidates: per address the hint(s) and the second-source checks (no build)
import json, collections, re, bisect, sys
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_p4a10'
FAM=sys.argv[1] if len(sys.argv)>1 else 'C7_unknown_pdb_hint'
rec=json.load(open(S+'/p4a/trk6/rec.json'))
A=[l.split('\t')[0] for l in open(S+'/plan4w/inv/ADDR_INVENTORY.tsv') if '\t%s\t'%FAM in l]
nw=collections.defaultdict(list)
for l in open(W+'/rebuild/candidates/manual/pending/2026-12-15_naming_census/NAMING_WORK.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); nw[q[0]].append(q)
def load(f):
    a2n={}; n2a=collections.defaultdict(list)
    for l in open(W+'/ghidra_out/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)<2 or not re.match(r'^[0-9a-f]{8}$',q[0]): continue
        x=int(q[0],16); a2n[x]=q[1]; n2a[q[1]].append(x)
    return a2n,n2a
R=load('egor_pdb_names.tsv'); F=load('fablewin_pdb_names.tsv')
D=set(l.split('\t')[0] for l in open(W+'/ghidra_out/egod_carved_names.tsv',errors='replace') if not l.startswith('#'))
rt=collections.defaultdict(list)
for l in open(W+'/rebuild/manifest/rtti-vtables-full.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3: rt[q[3]].append('%s@%s'%(q[0],q[2]))
# retail anchors: addresses whose tracker status is agree_pdb with one name
anc=sorted((int(a,16),r['names'][0]) for a,r in rec.items() if r.get('status')=='agree_pdb' and r.get('names') and len(r['names'])==1 and re.match(r'^[0-9a-f]{8}$',a) and int(a,16)<0x00c40000)
ak=[x for x,_ in anc]
def sandwich(a,h,P):
    a2n,n2a=P
    if h not in n2a: return None
    i=bisect.bisect_left(ak,a)
    # nearest anchors on each side whose names are in this PDB set
    lo=[(x,n) for x,n in anc[max(0,i-40):i] if n in n2a][-2:]
    hi=[(x,n) for x,n in anc[i+1:i+41] if n in n2a][:2]
    if not lo or not hi: return 'noanchor'
    pl=n2a[lo[-1][1]]; ph=n2a[hi[0][1]]
    for hp in n2a[h]:
        if any(p<hp for p in pl) and any(hp<p for p in ph) and min(abs(hp-p) for p in pl)<0x3000 and min(abs(p-hp) for p in ph)<0x3000: return 'ORDER'
    return 'out'
out=[]
for a in A:
    rows=nw.get(a,[]); x=int(a,16)
    hints=set()
    for q in rows:
        if len(q)>9 and q[9]:
            for h in q[9].split(' '):
                h=h.split(':',1)[-1]
                if h: hints.add(h)
    for h in sorted(hints):
        sets=('R' if h in R[1] else '')+('F' if h in F[1] else '')+('D' if h in D else '')
        sr=sandwich(x,h,R); sf=sandwich(x,h,F)
        sp=' || '.join('%s[%s,%s]'%(q[3],q[4],q[8].rstrip(',')) for q in rows)
        out.append((a,(rec.get(a) or {}).get('status'),h,sets,str(sr),str(sf),';'.join(rt.get(a,[]))[:60],sp[:400]))
print('address\tstatus\thint\tpdb_sets\tegor_order\tfablewin_order\trtti\tspellings')
for o in out: print('\t'.join(o))
