# table2.py FAMILY OUT : C7 / F1 proof table (no build). Per address and hint: Ego_r object order (nearest agree_pdb anchor on each side, exact
# position on both sides), FableWin object order (between the same anchors, hint's method name unique there), RTTI slot, conflicts (the hint
# spelled at another address in self_symbols / reloc_bindings / descriptive_names, or the hint offered at another C7/F1 address).
import json, collections, re, bisect, sys, os
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=os.environ.get('W', S+'/wt_p4a10')
FAM, OUT = sys.argv[1], sys.argv[2]
rec=json.load(open(S+'/p4a/trk6/rec.json'))
inv=[l.rstrip('\n').split('\t') for l in open(S+'/plan4w/inv/ADDR_INVENTORY.tsv')]
A=[q[0] for q in inv if len(q)>2 and q[2]==FAM]
HFAM=set(q[0] for q in inv if len(q)>2 and q[2] in ('C7_unknown_pdb_hint','F1_unverified_pdb_hint'))
nw=collections.defaultdict(list)
for l in open(W+'/rebuild/candidates/manual/pending/2026-12-15_naming_census/NAMING_WORK.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); nw[q[0]].append(q)
def hints_of(a):
    h=set()
    for q in nw.get(a,[]):
        if len(q)>9 and q[9]:
            for x in q[9].split(' '):
                x=x.split(':',1)[-1]
                if x: h.add(x)
    return h
def load(f):
    a2n={}; n2a=collections.defaultdict(list)
    for l in open(W+'/ghidra_out/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>1 and re.match(r'^[0-9a-f]{8}$',q[0]): x=int(q[0],16); a2n[x]=q[1]; n2a[q[1]].append(x)
    return a2n,n2a,sorted(a2n)
R=load('egor_pdb_names.tsv'); F=load('fablewin_pdb_names.tsv')
D=set(l.split('\t')[0] for l in open(W+'/ghidra_out/egod_carved_names.tsv',errors='replace') if not l.startswith('#'))
sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
cwd=os.getcwd(); os.chdir(W); cat=CP.catalog('.'); os.chdir(cwd)
ret=sorted(int(a,16) for a in cat if re.match(r'^[0-9a-f]{8}$',a) and int(a,16)<0x00c40000)
rt=collections.defaultdict(list)
for l in open(W+'/rebuild/manifest/rtti-vtables-full.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3: rt[q[3]].append('%s@%s'%(q[0],q[2]))
anc={int(a,16):r['names'][0] for a,r in rec.items() if r.get('status')=='agree_pdb' and r.get('names') and len(r['names'])==1 and re.match(r'^[0-9a-f]{8}$',a)}
# conflicts sources
use=collections.defaultdict(set)
for l in open(W+'/rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: use[q[1]].add('self:'+q[0])
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: use[q[0]].add('rb:'+q[1])
for l in open(W+'/rebuild/oracles/descriptive_names.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    for x in q[1:3]:
        if x.startswith('?'): use[x].add('desc:'+q[0].lower().replace('0x',''))
offered=collections.defaultdict(set)
for a in HFAM:
    for h in hints_of(a): offered[h].add(a)
def meth(h):
    m=re.match(r'^\?(\?[0-9A-Z_]|[^@?]+)@',h); return m.group(1) if m else h
def anchors(a,P):
    a2n,n2a,pa=P
    i=bisect.bisect_left(ret,a)
    if i>=len(ret) or ret[i]!=a: return None
    lo=hi=None
    for j in range(i-1,max(-1,i-60),-1):
        n=anc.get(ret[j])
        if n and len(n2a.get(n,[]))==1: lo=(j,ret[j],n,n2a[n][0]); break
    for j in range(i+1,min(len(ret),i+60)):
        n=anc.get(ret[j])
        if n and len(n2a.get(n,[]))==1: hi=(j,ret[j],n,n2a[n][0]); break
    return i,lo,hi
def order(a,h,P,exact):
    a2n,n2a,pa=P
    if h not in n2a: return ('noname','')
    r=anchors(a,P)
    if not r: return ('notstart','')
    i,lo,hi=r
    if not lo or not hi: return ('noanchor','')
    if not lo[3]<hi[3]: return ('anchors_reversed','')
    inside=[x for x in n2a[h] if lo[3]<x<hi[3]]
    an='lo %08x=%s; hi %08x=%s'%(lo[1],lo[2][:50],hi[1],hi[2][:50])
    if len(inside)!=1: return ('out',an)
    k0=bisect.bisect_left(pa,lo[3]); k1=bisect.bisect_left(pa,hi[3]); kh=bisect.bisect_left(pa,inside[0])
    same=[pa[k] for k in range(k0+1,k1) if meth(a2n[pa[k]])==meth(h)]
    if len(same)!=1: return ('ambiguous_method',an)
    if exact:
        if kh-k0==i-lo[0] and k1-kh==hi[0]-i: return ('EXACT',an)
        return ('between',an)
    return ('BETWEEN',an)
def blind(a,h,P):
    # name-blind (R10/R11): the bracket ordinal gives the PDB proc; only then is it compared with the hint
    a2n,n2a,pa=P
    r=anchors(a,P)
    if not r: return ('notstart','')
    i,lo,hi=r
    if not lo or not hi: return ('silent:noanchor','')
    if not lo[3]<hi[3]: return ('ambiguous:anchors_reversed','')
    k0=bisect.bisect_left(pa,lo[3]); k1=bisect.bisect_left(pa,hi[3])
    an='lo %08x=%s; hi %08x=%s'%(lo[1],lo[2][:50],hi[1],hi[2][:50])
    if h not in n2a: return ('silent:absent',an)
    if k1-k0!=hi[0]-lo[0]: return ('silent:counts %d/%d'%(k1-k0-1,hi[0]-lo[0]-1),an)
    proc=a2n[pa[k0+(i-lo[0])]]
    if proc==h: return ('PLACED',an)
    return ('contradicts:'+proc[:90],an)
rows=[]
for a in A:
    x=int(a,16)
    for h in sorted(hints_of(a)):
        sets=('R' if h in R[1] else '')+('F' if h in F[1] else '')+('D' if h in D else '')
        eo,ea=blind(x,h,R); fo,fa=blind(x,h,F)
        conf=sorted(u for u in use.get(h,()) if u.split(':')[1]!=a)+sorted('offered:'+o for o in offered.get(h,()) if o!=a)
        if eo.startswith('contradicts') or fo.startswith('contradicts'): tier='X'
        elif eo=='PLACED' and fo=='PLACED': tier='A'
        elif eo=='PLACED' or fo=='PLACED': tier='B'
        else: tier='C'
        if conf: tier+='!'
        sp=' || '.join('%s[%s]'%(q[3],q[8].rstrip(',')) for q in nw.get(a,[]))
        rows.append((a,(rec.get(a) or {}).get('status',''),tier,h,sets,eo,fo,';'.join(rt.get(a,[]))[:80],','.join(conf)[:200],ea,fa,sp[:400]))
with open(OUT,'w') as o:
    o.write('address\tstatus\ttier\thint\tpdb_sets\tegor_order\tfablewin_order\trtti\tconflicts\tegor_anchors\tfablewin_anchors\tspellings\n')
    for r in rows: o.write('\t'.join(r)+'\n')
print(collections.Counter(r[2] for r in rows))
