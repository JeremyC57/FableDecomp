"""olddel.py KIT [OBJDIR] [TREE]: table lines that the kit makes stale and that nothing deletes (gap of residual_ok, found by CB2 in C_STATICS_2, 2026-12-27).
A line of reloc_bindings.tsv (symbol, address) is stale when every landed row that binds it at HEAD (census cache) is a row of the kit and no new object of
the kit refers to the symbol from its own function. Each such line must be a delete in the kit's TABLE_CHANGES.tsv. With OBJDIR (ROW.new.obj / ROW.obj of a
trial) it works before the build: then it lists the stale lines and the kit rows whose text still names them, to be compared with the build. Exit 1: OPEN lines."""
import sys,os,struct,glob,collections,subprocess,re
S=os.environ['S']; L=os.environ['L']; K=sys.argv[1]; O=sys.argv[2] if len(sys.argv)>2 and sys.argv[2]!='-' else '%s/out/%s/_work/obj'%(L,K); T=sys.argv[3] if len(sys.argv)>3 else S+'/wt_coord'      # read only; a tree with a kit in it has no census entries for the edited rows
sys.path.insert(0,T+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import census_pairs as CP
def refs(p):
    d=open(p,'rb').read(); _,ns,_,sp,n,opt,_=struct.unpack_from('<HHIIIHH',d,0); st=sp+n*18; N={}; F=collections.defaultdict(set); i=0
    while i<n:
        o=sp+i*18; nm=(d[st+struct.unpack_from('<I',d,o+4)[0]:].split(b'\0',1)[0] if d[o:o+4]==b'\0\0\0\0' else d[o:o+8].rstrip(b'\0')).decode('latin1')
        v,sec,ty,cl,ax=struct.unpack_from('<IhHBB',d,o+8); N[i]=nm
        if sec>0 and cl in(2,3): F[sec].add(nm)
        i+=1+ax
    R=collections.defaultdict(set)
    for s in range(ns):
        q=struct.unpack_from('<8sIIIIIIHHI',d,20+opt+40*s)
        if q[0].startswith(b'.debug'): continue
        r={N.get(struct.unpack_from('<IIH',d,q[5]+10*k)[1]) for k in range(q[7])}
        for f in F[s+1]: R[f]|=r
        R['*']|=r
    return R
rows={l.split('\t')[0] for l in open('%s/k/%s/KIT.tsv'%(L,K)) if re.match('[0-9a-f]{8}\t',l)}
RT=os.environ['KITS']+'/'+K+'/rows.txt'
if os.path.exists(RT) and (len(sys.argv)<3 or sys.argv[2]=='-'): rows={l.split()[0] for l in open(RT) if re.match('[0-9a-f]{8}',l)}
P,miss=CP.pairs(T,S+'/census/cache'); B=CP.binders(P)
selfs={a:P.get(a+'#self') for a in rows}
KD=os.environ['KITS']+'/'+K; BUILT=len(sys.argv)<3 or sys.argv[2]=='-'
if os.path.exists(KD+'/SELF_SYMBOLS.tsv') and BUILT:
    for l in open(KD+'/SELF_SYMBOLS.tsv'):
        q=l.rstrip('\n').split('\t')
        if q[0] in selfs: selfs[q[0]]=q[1]
new={}; noobj=[]; noself=[]
for a in rows:
    f=[p for p in (O+'/%s.new.obj'%a,O+'/%s.obj'%a) if os.path.exists(p)]
    if not f: noobj.append(a); continue
    R=refs(f[0]); 
    if selfs[a] in R: new[a]=R[selfs[a]]
    else: noself.append(a); new[a]=R['*']
used=set().union(*new.values()) if new else set()
tab=[l.split('\t') for l in open(T+'/rebuild/oracles/reloc_bindings.tsv',encoding='utf-8').read().splitlines()[1:]]
de={(q[1],q[2].lower()) for q in (l.rstrip('\n').split('\t') for l in open(KD+'/TABLE_CHANGES.tsv')) if q[0]=='delete'} if os.path.exists(KD+'/TABLE_CHANGES.tsv') and BUILT else set()
st=op=ex=0
for q in tab:
    if len(q)<3: continue
    x,t=q[0],q[1].lower(); b=B.get((x,t),set())
    if not b or not b<=rows or b&set(noobj) or x in used: continue
    st+=1; ok=(x,t) in de; op+=not ok
    if not ok: print('OPEN' if BUILT else 'STALE',x[:170],t,'binders',' '.join(sorted(b)))
for x,t in sorted(de):
    if (B.get((x,t),set())-rows): ex+=1; print('DELETED BUT BOUND OUTSIDE',x[:150],t,sorted(B[(x,t)]-rows)[:5])
print('OLDDEL',K,'rows',len(rows),'no object',len(noobj),noobj[:4],'own function not found',len(noself),noself[:4],'census misses',len(miss),'stale lines',st,'deletes in the kit',len(de),'open',op if BUILT else '(trial)','deleted but bound outside',ex); sys.exit(BUILT and op+ex>0)
