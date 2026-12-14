# norm.py : normalise every respell unit's BINDINGS.tsv -> data/records.tsv (unit_path target_row renamed_addr old new kind resolved)
import glob,os,re,csv,sys,collections,struct
R='/home/user/FableDecomp/'; P=R+'rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/'
OUT=sys.argv[1]
bind=collections.defaultdict(list)  # witness -> [(sym,target)]
for l in open(R+'rebuild/oracles/reloc_bindings.tsv',errors='replace').read().splitlines()[1:]:
    q=l.split('\t')
    if len(q)>=3: bind[q[2]].append((q[0],q[1]))
selfs={}
for l in open(R+'rebuild/oracles/self_symbols.tsv',errors='replace').read().splitlines()[1:]:
    q=l.split('\t'); selfs[q[0]]=q[1] if len(q)>1 else ''
OLD=['old_symbol','before_symbol','old_name','old','previous']; NEW=['new_symbol','after_symbol','new_name','new','canonical','symbol']
H=re.compile(r'^(0x)?[0-9a-fA-F]{8}$')
rows=[]; prob=[]
units=sorted(glob.glob(P+'respell/*/BINDINGS.tsv')+glob.glob(P+'rows/*/respell/*/BINDINGS.tsv'))
for f in units:
    up=os.path.dirname(f)[len(P):]; row=os.path.basename(up)
    rd=list(csv.DictReader(open(f,errors='replace'),delimiter='\t',quoting=csv.QUOTE_NONE))
    for d in rd:
        old=next((d[k] for k in OLD if k in d and d[k] is not None),''); new=next((d[k] for k in NEW if k in d and d[k] is not None),'')
        kind=(d.get('kind') or d.get('action') or d.get('role') or d.get('site') or '').lower()
        if kind.isdigit(): kind='final'
        tgt=(d.get('target') or '').lower().replace('0x','')
        res='col'
        if not H.match(tgt or 'x'):
            tgt=''
            if kind=='self' or (old and old==selfs.get(row)): tgt=row; res='self'
            else:
                c=sorted(set(t for s,t in bind[row] if s==old))
                if len(c)==1: tgt=c[0]; res='table'
                else: res='unresolved:%d'%len(c)
        if 'symbol' in d and 'offset' in d and not old:   # final-binding layout: old = table spelling at (target, witness)
            c=sorted(set(s for s,t in bind[row] if t==tgt)); old='|'.join(c); res='final'
        rows.append((up,row,tgt,old,new,kind,res))
with open(OUT,'w') as o:
    o.write('unit\trow\ttarget\told\tnew\tkind\tresolved\n')
    for r in rows: o.write('\t'.join(r)+'\n')
ch=[r for r in rows if r[3]!=r[4]]
print('units',len(units),'records',len(rows),'changed',len(ch),'distinct changed targets',len(set(r[2] for r in ch)))
print(collections.Counter(r[6].split(':')[0] for r in ch)); print(collections.Counter(r[5] for r in ch).most_common(20))
