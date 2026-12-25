"""own7.py: address of every class table that a row's own function stores: the relocation field of the equal function in Fable.exe"""
import os,re,sys,struct,collections
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
D=os.environ['L']+'/v12/pk/'; E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; so=pe+24+struct.unpack_from('<H',E,pe+20)[0]
SEC=[struct.unpack_from('<8sIIII',E,so+40*i) for i in range(struct.unpack_from('<H',E,pe+6)[0])]
def off(v):
    for n,vs,va,rs,ro in SEC:
        if 0x400000+va<=v<0x400000+va+rs: return v-0x400000-va+ro
ren={l.split('\t')[0]:l.rstrip('\n').split('\t')[2] for l in open(D+'ren.tsv')}
for l in open(os.environ['W']+'/rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t')
    if len(q)>1: ren.setdefault(q[0],q[1])
B=collections.defaultdict(set)
for l in open(D+'rb.tsv'):
    q=l.split('\t')
    if len(q)>1: B[q[0]].add(q[1])
for a,n in ren.items(): B[n].add(a)
T=collections.defaultdict(collections.Counter)
import glob
for p in glob.glob(D+'obj/*.obj'):
    s,y=coff(p)
    for v in y.values():
        if v['sec']<=0 or v['cls']!=2 or not v['name'].startswith('?') or v['name'].startswith('??_7'): continue
        A=B.get(v['name'],set())
        if len(A)!=1: continue
        a=int(next(iter(A)),16); x=s[v['sec']-1]
        if v['value'] or off(a) is None: continue
        raw=x['raw']; f0=off(a); m=bytearray(E[f0:f0+len(raw)]); w=bytearray(raw)
        for r in x['rel']:
            for k in range(4):
                if r[0]+k<len(w): w[r[0]+k]=0; m[r[0]+k]=0
        n=x['size'] if x['size'] else len(raw)
        if bytes(m).rstrip(b'\xcc')!=bytes(w).rstrip(b'\xcc') and m!=w: continue
        for r in x['rel']:
            nm=y[r[1]]['name']
            if nm.startswith('??_7'): T[nm]['%08x'%struct.unpack_from('<I',E,f0+r[0])[0]]+=1
for n,c in sorted(T.items()):
    if len(c)>1: print('TWO',n,dict(c),file=sys.stderr)
    for v in c: print('%s\t%s'%(n,v))
