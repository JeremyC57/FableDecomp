"""mech.py ROWLIST OUTDIR [WORKERS] : mechanical cures of the cookbook, tried in batches; keeps a draft only when the row's own bytes stay equal, fewer
wrong used copies remain, no new wrong copy (used or unused) and no new strong function appears. OUTDIR/ROW.cpp, OUTDIR/result.jsonl. Changes: y pragma away, mode at
the end of the file, size pragma below the includes, existing header switches named for the home address or defined by the home's row, flags of the home's row, SizeOwner.inl."""
import sys,os,re,json,struct,collections,subprocess,time,glob
from concurrent.futures import ThreadPoolExecutor,ProcessPoolExecutor
S=os.environ['S'];W=os.environ['W'];CP=S+'/tmp1/cp/';rl,OUT=sys.argv[1:3];NW=int(sys.argv[3]) if len(sys.argv)>3 else 3
sys.path[:0]=[S+'/lanes/CB1/t',W+'/tools/decomp_pipeline'];os.environ['FABLE_ROOT']=W;os.environ['FABLE_HDR_OVERLAY']=CP+'out/drafts/inc_merged'+os.pathsep+W+'/rebuild/include'
sys.argv=['x'];os.chdir(W);import lib,verify_and_land as V;from neqx import read,bind,selfs,rd,dw
c=lib.cat();DROP={'/O2','/Oy','/W3','none','(none)'};PAIR={'00cdf160','00cddb10','004ab170','006e7bd0','006e7b80'}
flg=lambda a:tuple(f for f in c[a].get('CompilerFlags','').split() if f not in DROP)
src=lambda a:open(W+'/'+lib.src(a),errors='surrogateescape').read()
t,_=bind();own=dict(selfs())
for a,n in own.items():
    if n[:1]=='?' and not t.get(n):t[n].add(a)
LH=dict(l.rstrip('\n').split('\t') for l in open(os.environ['LEAFHOMES']))
for a,n in LH.items():
    if not t.get(n):t[n].add(a)
mk=lambda n:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',n);M={}
for n,A in t.items():
    if '?A0x' in n:M.setdefault(mk(n),set()).update(A)
def strong(o):
    d=open(o,'rb').read();ns,_,sp,n=struct.unpack_from('<HIII',d,2);st=sp+18*n;ch=[struct.unpack_from('<I',d,20+40*i+36)[0] for i in range(ns)];sel={};J=0;R=set()
    while J<n:
        r=d[sp+18*J:sp+18*J+18];v,s,ty,cl,x=struct.unpack_from('<IhHBB',r,8)
        if cl==3 and x and s>0 and v==0 and s not in sel:sel[s]=d[sp+18*(J+1)+14]
        if cl==2 and s>0 and ty==0x20 and (not ch[s-1]&0x1000 or sel.get(s)==1):R.add((d[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0] if r[:4]==b'\0'*4 else r[:8].rstrip(b'\0')).decode('latin1'))
        J+=1+x
    return {mk(x) for x in R}
def ev(z):
    a,o,leaf=z
    if not os.path.exists(o):return None
    try:s,Y=read(o)
    except Exception:return None
    N=[x for x in (leaf,own.get(a),LH.get(a)) if x];oe=None;H={};U=set();X=set()
    for y in Y:
        if y[2]>0 and y[3]==2 and s[y[2]][0].startswith('.text') and any(mk(y[0])==mk(k) or y[0]=='_'+k for k in N):
            b=bytearray(s[y[2]][1][y[1]:]);f=bytearray(rd(int(a,16),len(b)));g=bytearray(b);rel=[]
            for k,sn,ty in s[y[2]][2]:
                k-=y[1]
                if k>=0:g[k:k+4]=f[k:k+4]=b'\0'*4;rel.append((k,mk(sn) if sn[:1] not in '$.' else '$',ty))
            oe=(g==f,len(b),tuple(rel));break
    refs=collections.defaultdict(set)
    for i,q in s.items():
        if q[0][:6]=='.debug':continue
        for k,sn,ty in q[2]:
            if ty!=11:refs[sn].add(i)
    for y in Y:
        if y[0][:4]=='??_7' and y[2]>0:
            for q in t.get(y[0],[]):
                for k,sn,ty in s[y[2]][2]:
                    if k>=y[1]:H.setdefault(sn.replace('??_E','??_G',1),set()).add('%08x'%dw(int(q,16)+k-y[1]))
    for nm,v,i,cl in Y:
        if i<=0 or cl!=2 or not s[i][0].startswith('.text') or nm[:1]=='.':continue
        h=set(t.get(nm,[]))|H.get(nm,set())
        if not h and '?A0x' in nm:h=M.get(mk(nm),set())
        if not h or a in h or own.get(a)==nm or mk(own.get(a) or '')==mk(nm):continue
        b=bytearray(s[i][1][v:]);eq=False
        for hh in h:
            e=rd(int(hh,16),len(b))
            if e is None or len(e)<len(b):continue
            e=bytearray(e);bb=bytearray(b);w=0
            for k,sn,ty in s[i][2]:
                k-=v
                if k<0:continue
                if ty==20:
                    x=(struct.unpack_from('<I',e,k)[0]+int(hh,16)+k+4)&0xffffffff
                    if t.get(sn) and '%08x'%x not in t[sn]:w=1
                bb[k:k+4]=e[k:k+4]=b'\0'*4
            if bb==e and not w:eq=True;break
        if eq:continue
        r=refs.get(nm,set())|(refs.get('??_E'+nm[4:],set()) if nm[:4]=='??_G' else set())
        (U if r-{i} else X).add((sorted(h)[0],nm))
    return oe,U,X,strong(o)
# --- header switches that name an address
SW=collections.defaultdict(list)
for f in glob.glob(W+'/rebuild/include/engine/*.h')+glob.glob(W+'/rebuild/include/stlport/*.h'):
    L=open(f,errors='replace').read().split('\n')
    for i,l in enumerate(L):
        m=re.match(r'#\s*(?:if|ifdef|elif)\b.*?(FABLE_RETAIL_\w+)',l)
        if m and '!' not in l:
            for x in re.findall(r'0x([0-9A-Fa-f]{8})',' '.join(L[max(0,i-3):i+9])):
                x=x.lower()
                if m[1] not in SW[x]:SW[x].append(m[1])
SW['0041cce4']=SW['00429a45']=['FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27','FABLE_RETAIL_CANIMFILTERNOGROUP_DTOR_SIZE_BODY']
SW['0065d7ba']=['FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33'];SW['004d6915']=['FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32'];SW['004d6931']=['FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32']
SW['0040f020']=['FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER'];SW['004365b0']=['FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27'];SW['004aaa60']=['FABLE_RETAIL_CSCRIPTTHING_INLINE_GETPTHING']
SET={'004294e2':['FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY'],'004292c0':['FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27'],
 '00485dbc':['FABLE_RETAIL_STLP_COMPONENT_FILL_N_VISIBLE_PASS26','FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE','FABLE_RETAIL_STLP_VECTOR_OVERFLOW_NUISYSTEM_CCOMPONENT_SIZE_BODY'],
 '0042aab3':['FABLE_RETAIL_CCHARSTRING_LESS_INLINE','FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS','FABLE_RETAIL_CBASICSTRING_LESS_BODY','FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY'],
 '0042d5b1':['FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE','FABLE_RETAIL_STLP_CUISTATE_MAP_OWNERS_PASS28']}
_hd={}
def homedefs(h):
    if h not in _hd:
        try:_hd[h]=re.findall(r'^#\s*define\s+(FABLE_RETAIL_\w+)\s*(?://.*)?$',src(h),re.M)
        except Exception:_hd[h]=[]
    return _hd[h]
Yre=re.compile(r'^[ \t]*#pragma optimize\("y",\s*off\).*\n',re.M);Sre=re.compile(r'^[ \t]*#pragma optimize\("s",\s*on\).*\n',re.M);INC=re.compile(r'^#\s*include\b.*$',re.M)
def defs(x,ds,why):
    ds=[d for d in ds if not re.search(r'^#\s*define\s+%s\b'%d,x,re.M)]
    if not ds:return None
    m=INC.search(x)
    if not m:return None
    # before an #ifdef block that holds the first include
    p=m.start();q=x.rfind('\n#if',0,p)
    if q>=0 and '#endif' not in x[q:p]:p=q+1
    f=lambda d:'#define %s   // %s\n'%(d,why)+('// Inline-budget: %s (shared header) -- the copy of 0x%s has the bytes of its home with it\n'%(d,why.split()[0][2:]) if re.search('INLINE|OUTOFLINE',d) else '')
    return x[:p]+''.join(map(f,ds))+x[p:]
def y0(x):
    z=Yre.sub('',x);return z if z!=x else None
def mv(x):
    I=[m for m in INC.finditer(x)]
    if not I:return None
    e=I[-1].end();P=[m for m in Sre.finditer(x) if m.start()<e]
    if not P or re.search(r'optimize\("",\s*on\)',x[:e]):return None
    for m in reversed(P):x=x[:m.start()]+x[m.end():]
    I=[m for m in INC.finditer(x)];p=I[-1].end()+1;q=x.find('\n#endif',p-1);b=x.rfind('\n#if',0,p)
    if b>=0 and q>=0 and '\n#endif' not in x[b:p-1]:p=q+8 if x[q+7:q+8]=='\n' else x.find('\n',q+1)+1
    return x[:p]+'#ifdef _MSC_VER\n#pragma optimize("s", on)   // below the includes: header switches end with optimize("", on)\n#endif\n'+x[p:]
def end(x,mode,why):
    if '// mode at the end' in x:return None
    return x.rstrip('\n')+'\n\n#ifdef _MSC_VER\n#pragma optimize(%s, on)   // mode at the end of the file = mode of the template copies: %s\n#endif\n'%(mode,why)
def inl(x,sym):
    m=re.match(r'\?\?_G\?\$CIntelligentPointer@V(\w+)@@@@',sym)
    if not m or 'engine/CIntelligentPointer.h' not in x and 'CThing' not in x:return None
    I=[k for k in INC.finditer(x)]
    if not I or 'SizeOwner.inl' in x:return None
    p=I[-1].end()+1
    return x[:p]+'#define FABLE_SIZE_OWNER_POINTEE %s   // ??_G has the size-mode bytes of its home\n#include "engine/CIntelligentPointer_SizeOwner.inl"\n'%m[1]+x[p:]
def cands(a,x,fl,bad):
    C=[];seen={(x,fl)}
    def add(tag,z,f=None):
        f=fl if f is None else f
        if z and (z,f) not in seen:seen.add((z,f));C.append((tag,z,f))
    hs=sorted({h for h,_ in bad});o1='/O1' in fl;md='"ty"' if o1 else '""';w=lambda h:'0x%s as in Fable.exe'%h.upper()
    add('y',y0(x));m=mv(x)
    if Sre.search(x) or o1:add('end-speed',end(x,md,'speed'));z=y0(x);add('y+end-speed',z and end(z,md,'speed'))
    if not o1:add('end-size',end(x,'"s"','size'));z=y0(x);add('y+end-size',z and end(z,'"s"','size'))
    K=[]
    for h in hs[:14]:
        if h in SET:K.append((h,SET[h]))
        K+=[(h,[d]) for d in SW.get(h,[])[:7]]
        hd=[d for d in homedefs(h) if d not in x]
        if 0<len(hd)<=12:
            K.append((h,hd));K+=[(h,[d]) for d in hd if len(hd)>1][:8]
    lb=[d for h in ('0040f020','004365b0') if h in hs for d in SW[h]]
    if len(hs)>1 and lb:K.insert(0,(hs[0],['FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER','FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27']))
    n=0
    for h,ds in K:
        z=defs(x,ds,w(h))
        if not z or n>=26:continue
        n+=1;g='+'.join(ds) if len(ds)<4 else 'defines of '+h
        add(g,z)
        q=mv(z);add(g+' +s below',q);q=y0(z);add(g+' -y',q);q=q and mv(q);add(g+' -y +s below',q)
    for h,sy in sorted(bad):
        z=inl(x,sy);add('SizeOwner '+h,z)
        if z:add('SizeOwner %s -y'%h,y0(z))
        if h in c:
            nf=tuple(dict.fromkeys(fl+tuple(f for f in flg(h) if f.startswith(('/d2inl','/Gr')) and f not in fl)))
            if nf!=fl and len({f[:7] for f in nf if f[:6]=='/d2inl'})==sum(f[:6]=='/d2inl' for f in nf):add('flags '+' '.join(nf),x,nf);add('flags -y '+' '.join(nf),y0(x),nf)
    if m:add('s below',m)
    return C
V.use_toolset('');E=V.env()
def run_tool(exe,args,e,_t=300):
    cmd=([V.WINE] if V.WINE else [])+[str(exe)]+V.tool_args(args)
    try:return subprocess.run(cmd,capture_output=True,text=True,errors='replace',env=e,timeout=float(e.get('MECH_LIMIT',_t)))
    except subprocess.TimeoutExpired:return subprocess.CompletedProcess(cmd,124,'','TIMEOUT')
V.run_tool=run_tool;TD=OUT+'/_t'
def comp(J):           # J: list of (id,text,flags); objects in TD/id.obj. A text that cl refuses costs only itself: cl goes on with the next file
    G=collections.defaultdict(list)
    for i,x,f in J:
        open(TD+'/%s.cpp'%i,'w',errors='surrogateescape').write(x);G[f].append(i)
    TO={};Q=[(f,v[k:k+24]) for f,v in G.items() for k in range(0,len(v),24)]
    def job(q):
        f,v=q;g=V.BASE_FLAGS+list(f)
        def cl(v,lim):
            E2=dict(E,MECH_LIMIT=str(lim));r=V.cl(['/nologo','/c']+g+V.row_defines(g)+['/Fo'+TD+'/']+[TD+'/%s.cpp'%i for i in v],E2);return getattr(r,'returncode',None)==124 or TO.pop(tuple(v),None)
        t0=time.time();cl(v,45)
        if time.time()-t0>44:                       # one text keeps cl busy without end: go on behind it, single files get 12 s
            n=0;left=[i for i in v if not os.path.exists(TD+'/%s.obj'%i)]
            for i in left:
                if n>4:break
                t1=time.time();cl([i],float(os.environ.get('MECH_ONE','12')));n+=time.time()-t1>11
    with ThreadPoolExecutor(NW) as p:list(p.map(job,Q))
    for i,_,_ in J:os.unlink(TD+'/%s.cpp'%i)
if __name__=='__main__':
    os.makedirs(TD,exist_ok=True);done=set();RF=OUT+'/result.jsonl'
    if os.path.exists(RF):done={json.loads(l)['row'] for l in open(RF)}
    R=[a for a in open(rl).read().split() if a in c and a not in done and not c[a].get('Compiler')];T0=time.time()
    with ProcessPoolExecutor(NW) as PX:
        for k in range(0,len(R),60):
            B=R[k:k+60];st={};leaf={}
            for a in B:
                x=src(a);m=re.search(r'^// Leaf:\s*(\S+)',x,re.M);leaf[a]=m and m[1];st[a]=dict(x=x,f=flg(a),steps=[],live=True)
            comp([(a+'_b',st[a]['x'],st[a]['f']) for a in B]);r=list(PX.map(ev,[(a,TD+'/%s_b.obj'%a,leaf[a]) for a in B],chunksize=8))
            for a,e in zip(B,r):
                st[a]['e']=e;st[a]['e0']=e
                if not e or not e[0] or not e[0][0]:st[a]['live']=False;st[a]['why']='base not equal or no object'
            tot=0
            for rnd in range(5):
                J=[];I={}
                for a in B:
                    s=st[a]
                    if not s['live']:continue
                    bad={u for u in s['e'][1] if u[0] not in PAIR}
                    if not bad:s['live']=False;continue
                    for n,(g,x,f) in enumerate(cands(a,s['x'],s['f'],bad)):
                        i='%s_%d'%(a,n);J.append((i,x,f));I.setdefault(a,[]).append((i,g,x,f))
                if not J:break
                tot+=len(J)
                for q in range(0,len(J),900):comp(J[q:q+900])
                A=[(a,z) for a in I for z in I[a]];r=list(PX.map(ev,[(a,TD+'/%s.obj'%z[0],leaf[a]) for a,z in A],chunksize=16));best={}
                for (a,z),e in zip(A,r):
                    s=st[a]
                    if not e or not e[0] or not e[0][0] or e[0]!=s['e0'][0]:continue
                    if e[3]-s['e0'][3]:continue                                   # new strong function
                    if (e[1]|e[2])-(s['e0'][1]|s['e0'][2]):continue                # new wrong copy
                    n=len(e[1]);
                    if n<len(s['e'][1]) and (a not in best or (n,len(e[2]),abs(len(z[2])-len(s['x'])))<best[a][0]):best[a]=((n,len(e[2]),abs(len(z[2])-len(s['x']))),z,e)
                for a in I:
                    if a in best:_,z,e=best[a];st[a].update(x=z[2],f=z[3],e=e);st[a]['steps'].append(z[1])
                    else:st[a]['live']=False
                for x in os.listdir(TD):os.unlink(TD+'/'+x)
            with open(RF,'a') as o:
                for a in B:
                    s=st[a];e=s['e'];n0=len(s['e0'][1]) if s['e0'] else -1;n1=len(e[1]) if e else -1
                    if s['steps']:open(OUT+'/%s.cpp'%a,'w',errors='surrogateescape').write(s['x'])
                    o.write(json.dumps(dict(row=a,before=n0,after=n1,unused=len(e[2]) if e else -1,steps=s['steps'],flags=' '.join(s['f']) if s['f']!=flg(a) else None,left=sorted(e[1]) if e else [],why=s.get('why')))+'\n')
            d=[json.loads(l) for l in open(RF)]
            print(time.strftime('%T'),k+len(B),'of',len(R),'trials',tot,'cured',sum(x['after']==0 for x in d),'better',sum(0<x['after']<x['before'] for x in d),'same',sum(x['after']==x['before'] for x in d),'min %.1f'%((time.time()-T0)/60),flush=True)
