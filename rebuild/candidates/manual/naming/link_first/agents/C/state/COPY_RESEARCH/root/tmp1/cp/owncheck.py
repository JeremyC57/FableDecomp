"""owncheck.py JSONL.. [--drafts DIR] : the row's OWN function in every claimed draft: each call, jump and data reference must go where Fable.exe goes.
try.py masks these fields, so a call of a wrong function passes there. A name whose home is known must have the target of Fable.exe among its homes; a name without a home is
compared with the source of today: same offset, same name = as before; else listed as UNKNOWN. Compiled in batches. BAD lines end in the exit status."""
import sys,os,json,glob,re,struct
S='/tmp/claude-0/s/912842151751/scratchpad'
if not os.environ.get('CP_ENV'):
    os.execvp('bash',['bash','-c','. %s/tmp1/cps/env.sh; export S CP_ENV=1; exec nice -n 12 python3 "$@"'%S,'x',os.path.abspath(__file__)]+[os.path.abspath(a) if os.path.exists(a) else a for a in sys.argv[1:]])
CP=S+'/tmp1/cp/';A=sys.argv[1:];CO='--nocopies' not in A;A=[a for a in A if a not in('--copies','--nocopies')];DD=CP+'out/drafts'
if '--drafts' in A:i=A.index('--drafts');DD=A[i+1];del A[i:i+2]
W=os.environ['W'];os.environ.setdefault('MECH_ONE','100')   # large files need more than mech's 12 s
TDO=CP+'mech/oc%d'%os.getpid();sys.argv=['x','/dev/null',TDO,'2'];sys.path.insert(0,CP)
import mech;from neqx import read,rd;os.makedirs(mech.TD,exist_ok=True);t=mech.t
O=[json.loads(l) for f in A for l in open(f) if l.strip()];O=[o for o in O if o.get('kind') in('cured','cured-by-names','partly','flag-only') and o['row'] in mech.c]
def own(o,a,leaf):
    if not os.path.exists(o) or os.path.getsize(o)<20:return None
    s,Y=read(o);N=[x for x in (leaf,mech.own.get(a),mech.LH.get(a)) if x]
    for y in Y:
        if y[2]>0 and y[3]==2 and s[y[2]][0].startswith('.text') and any(mech.mk(y[0])==mech.mk(k) or y[0]=='_'+k for k in N):
            b=s[y[2]][1];return len(b)-y[1],{k-y[1]:(sn,ty,struct.unpack_from('<I',b,k)[0]) for k,sn,ty in s[y[2]][2] if k>=y[1]}
def copies(o):
    # targets of every used function whose name HAS a home: [(name, home, offset, callee, target)] for the best home
    if not os.path.exists(o) or os.path.getsize(o)<20:return []
    s,Y=read(o);ref={sn for q in s.values() if q[0][:6]!='.debug' for k,sn,ty in q[2]};out=[]
    for y in Y:
        if not(y[2]>0 and y[3]==2 and s[y[2]][0].startswith('.text') and y[0] in ref):continue
        hs=set(t.get(y[0],()))|mech.M.get(mech.mk(y[0]),set())
        if not hs:continue
        b=s[y[2]][1][y[1]:];R=[(k-y[1],sn,ty,struct.unpack_from('<I',s[y[2]][1],k)[0]) for k,sn,ty in s[y[2]][2] if k>=y[1]];best=None
        for h in sorted(hs):
            f=rd(int(h,16),len(b))
            if not f or len(f)<len(b):continue
            m={i for k,_,_,_ in R for i in range(k,k+4)}
            if any(f[i]!=b[i] for i in range(len(b)) if i not in m):continue
            L=[]
            for k,sn,ty,ad in R:
                e=struct.unpack_from('<I',f,k)[0];tg=(e+int(h,16)+k+4)&0xffffffff if ty==20 else (e-ad)&0xffffffff
                g=set(t.get(sn,()))|mech.M.get(mech.mk(sn),set())
                if g and '%08x'%tg not in g or not g and sn[:1]=='?' and not sn.startswith('??_C'):L.append((y[0],h,k,sn,'%08x'%tg,'home '+'/'.join(sorted(g)[:2]) if g else 'no home'))
            if best is None or len(L)<len(best):best=L
        out+=best or []
    return out
def used(o):
    # functions written AND used in the object whose name has no home: {name: size}
    if not os.path.exists(o) or os.path.getsize(o)<20:return {}
    s,Y=read(o);ref={sn for q in s.values() if q[0][:6]!='.debug' for k,sn,ty in q[2]}
    return {y[0]:len(s[y[2]][1])-y[1] for y in Y if y[2]>0 and y[3]==2 and s[y[2]][0].startswith('.text') and y[0] in ref and not t.get(y[0]) and not mech.M.get(mech.mk(y[0])) and '?A0x' not in y[0]}
G={};items=[]
for o in O:
    p=o.get('draft') and DD+'/'+os.path.basename(o['draft']);m=DD+'/mended/%s.cpp'%o['row']
    if o['kind']=='flag-only':p=W+'/'+mech.lib.src(o['row'])
    elif os.path.exists(m):p=m
    if not p or not os.path.exists(p):print(o['row'],'draft missing');continue
    inc=o.get('inc');inc=inc and (inc if inc.startswith('/') else DD+'/'+os.path.basename(inc.rstrip('/')));fl=tuple(f for f in o['flags'].split() if f not in mech.DROP) if o.get('flags') is not None else mech.flg(o['row'])
    G.setdefault(inc if inc and os.path.isdir(inc) else None,[]).append((o['row'],p,fl))
bad=unk=ok=nh=nc=0
rdt=lambda p:open(p,errors='surrogateescape').read()
for inc,v in G.items():
    ov=os.pathsep.join(x for x in (inc,CP+'out/drafts/inc_merged',W+'/rebuild/include') if x);os.environ['FABLE_HDR_OVERLAY']=ov;mech.E=mech.V.env()
    for k in range(0,len(v),200):
        J=[];
        for r,p,fl in v[k:k+200]:J+=[(r+'_d',rdt(p),fl),(r+'_b',mech.src(r),mech.flg(r))]
        mech.comp(J)
        for r,p,fl in v[k:k+200]:
            lf=lambda x:(re.search(r'^// Leaf:\s*(\S+)',x,re.M) or [0,None])[1];x=own(mech.TD+'/%s_d.obj'%r,r,lf(rdt(p)));y=own(mech.TD+'/%s_b.obj'%r,r,lf(mech.src(r)))
            if not x:print(r,'NO OWN FUNCTION / no object');bad+=1;continue
            L=[]
            for q,(sn,ty,ad) in sorted(x[1].items()):
                e=struct.unpack_from('<I',rd(int(r,16)+q,4))[0];tg=(e+int(r,16)+q+4)&0xffffffff if ty==20 else (e-ad)&0xffffffff
                old=y and y[1].get(q);same=old and mech.mk(old[0])==mech.mk(sn)
                h=set(t.get(sn,()))|mech.M.get(mech.mk(sn),set())
                if h and '%08x'%tg in h or same:continue
                if h:L.append('BAD at %x: %s has home %s, Fable.exe goes to %08x%s'%(q,sn[:90],'/'.join(sorted(h)[:2]),tg,'' if not old else ' (today: %s)'%old[0][:60]))
                elif sn[:1] in '?_' and not sn.startswith(('??_C','__real')):L.append('UNKNOWN at %x: %s -> %08x%s'%(q,sn[:90],tg,'' if not old else ' (today: %s)'%old[0][:60]))
            u=used(mech.TD+'/%s_d.obj'%r);v0={mech.mk(k) for k in used(mech.TD+'/%s_b.obj'%r)}
            for n,z in u.items():
                if mech.mk(n) not in v0:print(r,'NOHOME used copy new in the draft, not compared by any tool:',z,n[:170]);nh+=1
            if CO:
                w0={(mech.mk(c[0]),mech.mk(c[3])) for c in copies(mech.TD+'/%s_b.obj'%r)}
                for c in copies(mech.TD+'/%s_d.obj'%r):
                    new=(mech.mk(c[0]),mech.mk(c[3])) not in w0;nc+=new
                    print(r,'COPY%s %s (%s) at %x calls %s (%s), Fable.exe goes to %s'%('-NEW' if new else '-OLD',c[0][:90],c[1],c[2],c[3][:90],c[5],c[4]))
            b=[l for l in L if l[:3]=='BAD'];bad+=bool(b);unk+=bool(L) and not b;ok+=not L
            for l in L:print(r,l)
        for f in os.listdir(mech.TD):os.unlink(mech.TD+'/'+f)
import shutil;shutil.rmtree(TDO)
print('OWNCHECK rows ok',ok,'with unknown names only',unk,'BAD',bad,'| new used copies without a home',nh,'| wrong targets in used copies, new',nc,flush=True);sys.exit(bool(bad))
