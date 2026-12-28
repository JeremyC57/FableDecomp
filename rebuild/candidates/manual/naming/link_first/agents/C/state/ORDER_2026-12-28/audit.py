"""audit.py [ORDDIR]: main's own check of the combined order; reads only the inputs and the written tables, no planner code."""
import csv,json,glob,sys,re,os,collections
S='/tmp/claude-0/s/912842151751/scratchpad/';D=(sys.argv[1] if len(sys.argv)>1 else S+'tmp1/ord').rstrip('/')+'/'
T=lambda f:[l.rstrip('\n').split('\t') for l in open(D+f,errors='replace')][1:]
O=T('ORDER.tsv');K=[r[2] for r in O];lane={r[2]:r[1] for r in O};pos={k:i for i,k in enumerate(K)};need={r[2]:[x for x in re.split(r'[ ,]+',r[13]) if x.startswith('C_')] for r in O};hrs={r[2]:float(r[14]) for r in O};bad=[]
F=collections.defaultdict(list)
for r in T('KIT_FILES.tsv'):F[r[1]].append((r[0],r[2]))
I=T('KIT_ITEMS.tsv');L=T('LATER.tsv')
N={r[2].lower().replace('0x','') for r in I if r[1]=='N'};W={r[2] for r in I if r[1]!='N'};LN={r[1].lower().replace('0x','') for r in L if r[0]=='N'};LW={x for r in L if r[0]!='N' for x in re.findall(r'\b[0-9a-f]{8}\b',r[1]+' '+r[2])}
ws={json.loads(l)['a'].lower().replace('0x','') for f in glob.glob(S+'tmp1/ws/out/[BS]*.jsonl') for l in open(f) if l.strip()}
print('names: workset',len(ws),'in kits',len(N&ws),'later',len(LN&ws),'MISSING',len(ws-N-LN),sorted(ws-N-LN)[:8])
wr=set()
for f in glob.glob(S+'tmp1/cp/in/*.tsv')+glob.glob(S+'tmp1/cp/ALL_WRONG_0*.tsv'):
    for l in open(f,errors='replace'):
        m=re.match(r'([0-9a-f]{8})\t',l)
        if m:wr.add(m[1])
print('copies: rows with wrong copies',len(wr),'in kits',len(W&wr),'later',len(LW&wr),'MISSING',len(wr-W-LW),sorted(wr-W-LW)[:8],'both',len(W&LW))
for k,v in need.items():
    for x in v:
        if x not in pos:bad.append('%s needs unknown %s'%(k,x))
        elif pos[x]>pos[k]:bad.append('%s needs later %s'%(k,x))
def reach(k,seen=None):
    st=[k];seen=set()
    while st:
        for y in need[st.pop()]:
            if y not in seen:seen.add(y);st.append(y)
    return seen
R={k:reach(k) for k in K};col=0
for f,v in F.items():
    ks=[k for k,_ in v]
    if len(set(ks))!=len(ks):bad.append('twice in one kit: '+f)
    ed=[k for k,h in v if not h.startswith('thin')]
    for i,a in enumerate(ks):
        for b in ks[i+1:]:
            x,y=(a,b) if pos.get(a,0)<pos.get(b,0) else (b,a)
            if x not in R.get(y,()):
                col+=1
                if col<9:bad.append('no order between %s and %s for %s'%(x,y,f))
print('files',len(F),'in several kits',sum(len(v)>1 for v in F.values()),'pairs without an order',col)
end={};t=collections.Counter()
for k in K:
    s=max([t[lane[k]]]+[end[x] for x in need[k]]);end[k]=s+hrs[k];t[lane[k]]=end[k]
print('lanes end',dict(t))
W2=S+'wt_coord/'
rows=set(os.path.relpath(p,W2) for g in ('rebuild/src/compiled/**/*.cpp',) for p in glob.glob(W2+g,recursive=True))
new=[f for f in F if not os.path.exists(W2+f) and not any(h.startswith('new') for _,h in F[f])]
print('files not in the tree and not marked new',len(new),new[:5]);tst=[f for f in F if f.startswith('rebuild/src/compiled/')]
odd=[f for f in F if not re.match(r'rebuild/(src/compiled|include|tests|oracles|src)/',f)];print('odd paths',len(odd),odd[:6]);print('protected',[f for f in F if re.search(r'gate|coordinator|link_first|CLAUDE|slot_copy|pad_align|\.py$',f)][:6])
print('PROBLEMS',len(bad));print('\n'.join(bad[:15]))
