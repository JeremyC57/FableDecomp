# probe_cover.py : where does each finding of link_probe2/for_account_B.tsv stand (landed or handed-over kit, a sheet in the plan, nothing)
import csv,os,re,glob,collections,subprocess
R='/home/user/FableDecomp/'; S='/opt/fable_lane/sr/'; P=R+'rebuild/candidates/manual/naming/link_first/probe/link_probe2/for_account_B.tsv'
F=[l.rstrip('\n').split('\t') for l in open(P,errors='replace')][1:]
snap={'B_CATEGORY_1'}  # kits: every kit folder; a symbol deleted/replaced or an edited address
sym={}; addr=collections.defaultdict(set); K='/opt/fable_lane/codex_review/kits/'
for k in os.listdir(K):
    t=K+k+'/TABLE_CHANGES.tsv'
    if os.path.exists(t):
        for r in csv.DictReader(open(t,errors='replace'),delimiter='\t'):
            if r['action'] in('delete','replace'): sym[r['symbol']]=k
    for d,_,fs in os.walk(K+k+'/stage/rebuild/src'):
        for f in fs:
            m=re.search(r'([0-9a-f]{8})\.cpp$',f)
            if m: addr[m.group(1)].add(k)
sheet=collections.defaultdict(set); text={}
plan={}
for r in csv.reader(open(S+'kitplans/KITPLAN.tsv',errors='replace'),delimiter='\t'):
    if len(r)>2:
        for g in r[2].split(): plan[g]=r[1]
for d in glob.glob(S+'sheets/*/'):
    g=d.split('/')[-2]
    for n in('rows.tsv','tables.tsv','SHEET.md'):
        if os.path.exists(d+n):
            b=open(d+n,errors='replace').read(); text[g]=text.get(g,'')+b
    for a in set(re.findall(r'\b0?0?x?([0-9a-f]{8})\b',open(d+'rows.tsv',errors='replace').read() if os.path.exists(d+'rows.tsv') else '')): sheet[a].add(g)
symsheet={}
for g,b in text.items():
    for s in re.findall(r'[?_][^\s`,;]+',b): symsheet.setdefault(s,set()).add(g)
out=open(S+'PROBE_COVER.tsv','w'); out.write('state\twhere\tfinding\taddress\tsymbol\tdetail\n'); C=collections.Counter()
for q in F:
    f,a,s=q[0],q[1].lower(),q[2]; det=q[3] if len(q)>3 else ''
    bo=set(re.findall(r'\b[0-9a-f]{8}\b',det)); st='OPEN'; w=''
    if s in sym: st,w='KIT_SYMBOL',sym[s]
    elif s in symsheet: st,w='SHEET_SYMBOL',' '.join(sorted(symsheet[s]))
    elif a in addr: st,w='KIT_ADDR',' '.join(sorted(addr[a]))
    elif a in sheet: st,w='SHEET_ADDR',' '.join(sorted(sheet[a]))
    elif any(b in addr for b in bo): st,w='KIT_BOUND',' '.join(sorted({x for b in bo for x in addr.get(b,())}))
    elif any(b in sheet for b in bo): st,w='SHEET_BOUND',' '.join(sorted({x for b in bo for x in sheet.get(b,())}))
    C[(f,st)]+=1; out.write('\t'.join((st,w[:200],f,a,s,det))+'\n')
fs=sorted({x for x,_ in C}); ss=['KIT_SYMBOL','SHEET_SYMBOL','KIT_ADDR','SHEET_ADDR','KIT_BOUND','SHEET_BOUND','OPEN']; print('finding'.ljust(28),*ss)
for x in fs: print(x.ljust(28),*[str(C[(x,y)]).rjust(len(y)) for y in ss])
