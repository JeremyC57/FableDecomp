"""gone_scan.py KIT... : every class table that a row of the kit writes at HEAD and not any more needs a row, in the kit or landed, that writes it whole (gate step 6, VT_GONE.tsv).
Reads qk/KIT/c/ROW.{h,n}.obj (CB4 lane). Per table: OK <pair is in VT_GONE.tsv or the same table goes on under a new name in the row>, LINE <a VT_GONE.tsv line to add>, NONE <no whole emitter: needs a row>."""
import os,sys,glob,re,subprocess,collections
S='/tmp/claude-0/s/912842151751/scratchpad/'; C=S+'lanes/CB4/'; sys.path.insert(0,C+'r'); sys.argv,ARG=[sys.argv[0]],sys.argv[1:]
import vt; os.chdir(S+'wt_cb4_t'); LT=S+'wt_cb4_t/tools/decomp_pipeline/linux_lane/lane_tools'; sys.path.insert(0,LT+'/naming_batch'); import census_pairs as CP; ent=CP.catalog('.')
BR=collections.defaultdict(list)
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if p[0].startswith('??_7') and len(p)>2: BR[int(p[1],16)].append((p[0],p[2]))
def head(a,T):
    for o in (C+'q/%s.h.obj'%a,T+'/%s.h.obj'%a):
        if os.path.exists(o): return o
    o=C+'q/%s.h.obj'%a; f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)
    if not f: return None
    fl=[x for x in ent[a].get('CompilerFlags','').split() if x not in ('/O2','/Oy','/W3')]; subprocess.run(['timeout','60','python3','-I',LT+'/c32x/fx/cc.py',f[0],o]+fl,capture_output=True); return o if os.path.exists(o) else None
def tabs(o,N={}):
    r={}
    for n,sl in vt.read(o):
        A=vt.bind.get(n) or N.get(n); A=A if A and len(A)==1 else None
        if not A: r[n]=(None,'?'); continue
        A=next(iter(A)); ok=len(sl)==vt.size(A) and all((w=='__purecall')==(vt.rd(A+4*s)==0xbfea08) for s,w in enumerate(sl)); r[n]=(A,'WHOLE' if ok else 'SHORT %d/%d'%(len(sl),vt.size(A)))
    return r
for K in ARG:
    T=C+'qk/%s/c'%K; rows=open(C+'in/%s/rows.txt'%K).read().split(); G=[l.rstrip('\n').split('\t') for l in open(C+'in/%s/VT_GONE.tsv'%K)][1:] if os.path.exists(C+'in/%s/VT_GONE.tsv'%K) else []; NW={}; ST=collections.Counter()
    for a in rows:
        if os.path.exists(T+'/%s.n.obj'%a): NW[a]=tabs(T+'/%s.n.obj'%a)
        else: print(K,a,'NO OBJECT')
    for a in NW:
        o=head(a,T)
        if not o: print(K,a,'NO HEAD OBJECT'); continue
        H=tabs(o)
        for n in sorted(set(H)-set(NW[a])):
            A=H[n][0]; g=[x for x in G if x[0]==a and x[1]==n]
            if g and g[0][2] in NW and g[0][3] in NW[g[0][2]]:
                st=NW[g[0][2]][g[0][3]][1]; ST['pair '+('ok' if st=='WHOLE' else 'BAD')]+=1
                if st!='WHOLE': print(K,a,'PAIR',g[0][2:],st)
                continue
            em=[(b,m) for b in NW for m,(B,w) in NW[b].items() if A and B==A and w=='WHOLE' ]; em.sort(key=lambda x:x[0]!=a); src='kit'
            if not em and A:
                src='landed'
                for m,b in BR[A]:
                    if b in NW: continue
                    q=head(b,T); t=tabs(q) if q else {}
                    if t.get(m,(0,''))[1]=='WHOLE': em=[(b,m)]; break
            if em: ST['LINE']+=1; print(K,'LINE',a,n,em[0][0],em[0][1],src)
            else: ST['NONE']+=1; print(K,'NONE',a,n,'%08x'%A if A else 'no address',H[n][1],'landed writers',[b for m,b in BR.get(A,[])][:6])
    print('==',K,len(rows),'rows',dict(ST))
