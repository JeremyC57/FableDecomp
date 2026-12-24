import os,struct,csv,re,glob,collections
import capstone
S=os.environ['S']; T=S+'/tabsweep'; W=T+'/snap'; OUT='rebuild/candidates/manual/naming/link_first/agents/A/table_sweep_2026-12-24'; os.makedirs(OUT,exist_ok=True)
d=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
SEC=[struct.unpack_from('<IIII',d,o+40*k+8) for k in range(n)]; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
def code(v,N=400):
    for vs,va,rs,rp in SEC:
        if va+0x400000<=v<va+0x400000+rs: x=rp+v-va-0x400000; return d[x:x+N]
    return b''
memo={}
def body(v):   # decoded text up to the first ret / jump out, direct targets absolute, or None when no end within 400 bytes
    if v in memo: return memo[v]
    r=[]; far=v
    for i in md.disasm(code(v),v):
        t=i.op_str
        if i.mnemonic[0]=='j':
            try: x=int(t,16)
            except ValueError: x=None
            if x and v<=x<v+400: far=max(far,x); t='+%x'%(x-v)
        r.append(i.mnemonic+' '+t)
        if i.mnemonic in('ret','jmp') and i.address>=far: memo[v]=tuple(r); return memo[v]
    memo[v]=None; return None
home=collections.defaultdict(set); selfof={}
for l in open(W+'/oracles/self_symbols.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1 and re.fullmatch('0[01][0-9a-f]{6}',p[0]): home[p[1]].add(int(p[0],16)); selfof[p[0]]=p[1]
for l in open(W+'/oracles/reloc_bindings.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1 and re.fullmatch('0[01][0-9a-f]{6}',p[1]): home[p[0]].add(int(p[1],16))
for s in glob.glob(W+'/src/compiled/*/*/*.cpp'):
    if s.endswith('_test.cpp'): continue
    m=re.search(r'Leaf: ([?@_]\S+)',open(s,errors='replace').read(5000)); a=re.search(r'_(\w{8})\.cpp$',s)
    if m and a and a[1] not in selfof: home[m[1]].add(int(a[1],16)); selfof[a[1]]=m[1]
P='rebuild/candidates/manual/naming/link_first/agents/C'; tabs=set(l.split('\t')[1] for l in open(P+'/lists/TABLES.tsv',errors='replace') if l.count('\t')>2)
claim={}
for l in open('rebuild/candidates/manual/COORDINATION_CLAIMS.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>4:
        for a in p[2].split(','): claim[a.strip()]=p[1] if p[4]=='claimed' else '-'
tab=collections.defaultdict(list); sev=collections.defaultdict(lambda:[set(),set()]); noa=collections.defaultdict(set)
for f in glob.glob(T+'/out_*.tsv'):
    for l in open(f):
        p=l.rstrip('\n').split('\t')
        if p[4]=='NOADDR': 
            if p[2]: sev[p[1]][0].add(p[0]); sev[p[1]][1]|=set(p[2].split(','))
            else: noa[p[1]].add(p[0])
            continue
        tab[(p[2],p[1])].append((p[0],[x.split(':',3) for x in p[5].split('|')] if p[4]=='BAD' else []))
K=collections.Counter(); C=collections.Counter(); TL=[]; SL=[]; NM=collections.defaultdict(set)
for (a,nm),L in tab.items():
    sl=collections.defaultdict(set); hr=set()
    for r,B in L:
        for s,k,g,w in B:
            if k=='OTHER':
                H=home.get(w,set())|(home.get(w.replace('??_E','??_G',1),set()) if w[:4]=='??_E' else set()); b=body(int(g,16))
                if b and any(body(h)==b for h in H): k='SAMECODE'
            sl[(int(s),k,g,w)].add(r)
            if k in('OTHER','PURE','STUB'): hr.add(r)
            else: NM[(w,g,k)].add(r)
    c='right' if not sl else 'name' if not hr else 'A' if len(hr)==len({r for r,_ in L}) else 'B'; C[c]+=1
    for x in sl: K[x[1]]+=1
    if c in 'AB' and hr:
        TL.append((c,a,nm,len({r for r,_ in L}),len(hr),len({x[0] for x in sl if x[1] in('OTHER','PURE','STUB')}),'yes' if nm in tabs else 'no',','.join('%s:%s'%(r,claim.get(r,'-')) for r in sorted(hr))))
        for x in sorted(sl):
            if x[1] in('OTHER','PURE','STUB'): SL.append((c,a,nm,x[0],x[1],x[2],selfof.get(x[2],''),x[3],','.join(sorted(sl[x]))))
TL.sort(key=lambda r:(r[0],-r[5],r[1])); SL.sort(key=lambda r:(r[0],r[1],r[3]))
def w(f,h,R):
    with open(OUT+'/'+f,'w') as q: q.write(h+'\n'); q.writelines('\t'.join(map(str,r))+'\n' for r in R)
w('TABLES.tsv','class\ttable\tname\trows_holding_it\trows_wrong\twrong_slots\tin_lists_TABLES\twrong_rows_and_claim',TL)
w('SLOTS.tsv','class\ttable\tname\tslot\tkind\tfable_exe\tlanded_name\tour_name\trows',SL)
w('SHARED_NAMES.tsv','name\ttables\trows',[(k,','.join(sorted(v[1])),','.join(sorted(v[0]))) for k,v in sorted(sev.items(),key=lambda x:-len(x[1][0]))])
w('NO_ADDRESS.tsv','name\trows',[(k,','.join(sorted(v))) for k,v in sorted(noa.items(),key=lambda x:-len(x[1]))])
w('NAMES.tsv','kind\tour_name\tfable_exe\tlanded_name\trows',[(k,a,g,selfof.get(g,''),','.join(sorted(v))) for (a,g,k),v in sorted(NM.items(),key=lambda x:-len(x[1]))])
R={x.split(':')[0] for t in TL for x in t[7].split(',')}
print('tables',dict(C),'distinct slots',dict(K)); print('A',sum(t[0]=='A' for t in TL),'B',sum(t[0]=='B' for t in TL),'not on lists',sum(t[6]=='no' for t in TL),'rows',len(R),'names',len(NM)); print('names whose target is landed under another name',sum(1 for (a,g,k) in NM if k=='NOHOME' and g in selfof),'target has no row',sum(1 for (a,g,k) in NM if k=='NOHOME' and g not in selfof))
