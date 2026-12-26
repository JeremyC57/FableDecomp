"""slothome.py [KIT..]: without objects. For every slot of every class table (tt/rttivt.tsv: class, table, slot, function) at HEAD (wt_coord): the name of the function's home (self_symbols.tsv)
against all names bound to the address (reloc_bindings.tsv). One bound name equal to the home = no gap; another bound name = a table may write it and vtgate2 takes it.
With kits: only tables whose address is named in the kit's README. Output r: table slot function HOME other names binder rows."""
import sys,re,collections,csv
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; W=S+'wt_coord/'
N=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s).replace('??_E','??_G',1)
SELF={}
for l in open(W+'rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: SELF[q[0].lower()]=q[1]
B=collections.defaultdict(lambda: collections.defaultdict(set))
for l in open(W+'rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: B[q[1].lower()][q[0]].add(q[2] if len(q)>2 else '')
T=[l.rstrip('\n').split('\t') for l in open(L+'tt/rttivt.tsv')]
# every slot, read from Fable.exe: from the table's first slot to the first dword that is no .text address or to the next table
import os,struct
E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; ns=struct.unpack_from('<H',E,pe+6)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SEC=[(E[so+40*i:so+40*i+8].rstrip(b'\0'),)+struct.unpack_from('<IIII',E,so+40*i+8) for i in range(ns)]
TX=[(v+0x400000,v+0x400000+z) for n,z,v,rs,rp in SEC if n==b'.text'][0]
def u(va):
    for n,z,v,rs,rp in SEC:
        if v+0x400000<=va<v+0x400000+rs: return struct.unpack_from('<I',E,rp+va-v-0x400000)[0]
ST=sorted({int(re.sub('^0x','',q[1].lower()),16) for q in T if re.match('(0x)?[0-9a-fA-F]{8}$',q[1])}); SS=set(ST); NT=[]
for s in ST:
    k=0
    while k<400:
        w=u(s+4*k)
        if w is None or not TX[0]<=w<TX[1] or (k and s+4*k in SS): break
        NT.append(('', '%08x'%s, str(k), '%08x'%w)); k+=1
T=NT
hx=lambda x: re.sub('^0x','',x.lower()).zfill(8)
kits=sys.argv[1:] or [None]
for K in kits:
    want=None
    if K:
        t=open(S+'codex_review/kits/%s/README.md'%K).read(); want={x.lower() for x in re.findall(r'\b(?:0x)?(01[2-3][0-9A-Fa-f]{5})\b',t)}
    F=collections.defaultdict(list); tb=set()
    for q in T:
        if len(q)<4: continue
        t,k,a=hx(q[1]),q[2],hx(q[3])
        if want is not None and t not in want: continue
        tb.add(t)
        h=SELF.get(a)
        if not h: continue
        o=[n for n in B.get(a,{}) if N(n)!=N(h)]
        if o: F[a].append((t,k))
    print('SLOTHOME',K,'tables',len(tb),'functions with a second bound name',len(F))
    # homes whose own name cannot be a slot's name: a free function, a C name, a non-virtual member (Q/I/A..E access), or slot 0 without ??_G
    V=re.compile(r'@@[EMU][AB]E|^\?\?_[GE]|^__purecall|^\?\?1.*@@[EMU]AE@XZ')
    P=collections.defaultdict(list)
    for q in T:
        if want is not None and q[1] not in want: continue
        h=SELF.get(q[3])
        if h and (not V.search(h)): P[q[3]].append((q[1],q[2]))
    print('SLOTHOME',K,'homes with a name no slot can have',len(P))
    if K:
        for a in sorted(P): print('NOTVIRTUAL',a,'%d tables, first %s slot %s'%(len(P[a]),*P[a][0]),SELF[a][:200],'| bound:',' '.join(sorted(B.get(a,{})))[:200])
    for a in sorted(F):
        o=[(n,sorted(B[a][n])) for n in B[a] if N(n)!=N(SELF[a])]
        print('\t'.join([a,'%d tables, first %s slot %s'%(len(F[a]),F[a][0][0],F[a][0][1]),'HOME '+SELF[a]]+['%s <%s>'%(n,' '.join(r)) for n,r in o]))
