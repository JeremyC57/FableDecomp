"""tablen.py: length of every table in the sweep's output against Fable.exe. The retail table ends before the next word that is no address in .text, before the next known
table start (RTTI manifest, reloc_bindings ??_7) and before the next address that a `mov [reg+disp], imm32` stores (2026-12-24, second version: any four bytes that look like an address cut tables short)."""
import os,struct,csv,re,glob,collections,sys
sys.path.insert(0,'tools/decomp_pipeline/crawl'); import rtti as RTTI_; FNST=RTTI_._starts()   # third version: a string behind a table is no slot (C, 21:42 UTC)
S=os.environ['S']; T=S+'/tabsweep'; OUT='rebuild/candidates/manual/naming/link_first/agents/A/table_sweep_2026-12-24'
d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
SEC=[(d[o+40*k:o+40*k+8].rstrip(b'\0').decode(),)+struct.unpack_from('<IIII',d,o+40*k+8) for k in range(n)]; print([(s[0],hex(s[2]+0x400000),hex(s[1])) for s in SEC])
def rd(v):
    for _,vs,va,rs,rp in SEC:
        if va+0x400000<=v<va+0x400000+rs-3: return struct.unpack_from('<I',d,rp+v-va-0x400000)[0]
tx=[s for s in SEC if s[0]=='.text'][0]; lo,hi=tx[2]+0x400000,tx[2]+0x400000+tx[1]
ref=set(); rl=[s for s in SEC if s[0]!='.text']; L0=min(s[2] for s in rl)+0x400000; H0=max(s[2]+s[1] for s in rl)+0x400000
tb=[s for s in SEC if s[0]=='.text'][0]; X=d[tb[4]:tb[4]+tb[3]]   # only the operand of an instruction that stores a table counts as a reference: mov dword [reg+disp], imm32
for m in re.finditer(rb'\xc7(?:[\x00-\x03\x06\x07]|[\x40-\x43\x45-\x47].|\x44\x24.|\x04\x24|[\x80-\x83\x85-\x87]....|\x84\x24....)(?=(....))',X,re.S):
    x=struct.unpack('<I',m[1])[0]
    if L0<=x<H0: ref.add(x)
start=set(); rtti=collections.Counter(); rn={}
for l in open('rebuild/manifest/rtti-vtables-full.tsv'):
    p=l.split('\t')
    if len(p)>2 and re.fullmatch('0[01][0-9a-f]{6}',p[1]): start.add(int(p[1],16)); rtti[p[1]]=max(rtti[p[1]],int(p[2])+1)
for l in open(T+'/oracle_rb.tsv') if os.path.exists(T+'/oracle_rb.tsv') else open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    p=l.split('\t')
    if p[0][:4]=='??_7' and re.fullmatch('0[01][0-9a-f]{6}',p[1].strip()): start.add(int(p[1],16))
def length(a):
    k=0
    while True:
        v=a+4*k; w=rd(v)
        if w is None or not lo<=w<hi or RTTI_.ends_table(w,rd(v+4) or 0,FNST) or (k and (v in start or v in ref)): return k
        k+=1
tab=collections.defaultdict(lambda:collections.defaultdict(set)); bad={}
for f in glob.glob(T+'/out_*.tsv'):
    for l in open(f):
        p=l.rstrip('\n').split('\t')
        if p[4]!='NOADDR': tab[(p[2],p[1])][int(p[3])].add(p[0]); 
AB={(r['table'],r['name']):r['class'] for r in csv.DictReader(open(OUT+'/TABLES.tsv'),delimiter='\t')}
R=[]; C=collections.Counter(); dis=0; DIS=[]
for (a,nm),V in tab.items():
    k=length(int(a,16)); 
    if rtti[a] and rtti[a]!=k: dis+=1; DIS.append((a,nm,k,rtti[a]))
    sh=set().union(*[v for c,v in V.items() if c<k]) if any(c<k for c in V) else set(); lg=set().union(*[v for c,v in V.items() if c>k]) if any(c>k for c in V) else set(); ok=any(c==k for c in V)
    if k==0: C['no text word at the start']+=1; continue
    if sh or lg: R.append(('short' if sh else 'long','no' if ok else 'all',a,nm,k,rtti[a] or '',','.join(map(str,sorted(V))),AB.get((a,nm),'-'),','.join(sorted(sh or lg)))); C[R[-1][0]+(' every object' if not ok else ' some')+(' (in TABLES.tsv)' if (a,nm) in AB else ' (new)')]+=1
    else: C['right length']+=1
R.sort(key=lambda r:(r[0]!='short',r[1]!='all',-(r[4]-int(r[6].split(',')[-1])),r[2]))
with open(OUT+'/LENGTH.tsv','w') as q: q.write('kind\tevery_object\ttable\tname\tslots_fable_exe\tslots_rtti_manifest\tslots_ours\tclass_in_TABLES\trows\n'); q.writelines('\t'.join(map(str,r))+'\n' for r in R)
print(dict(C)); print('length differs from the RTTI manifest',dis,DIS[:14]); 
for r in R[:12]: print(r[:8],r[8][:30])
for r in [r for r in R if r[0]=='long'][:8]: print(r[:8],r[8][:30])
