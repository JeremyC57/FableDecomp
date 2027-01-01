"""lib7.py : helpers of ED7. cat() = catalog of the tree W; comp(stage,rows,out) = objects as the gate compiles them (cc.py, the row's flags, headers of the stage first); funcs(obj) = every external function {name:(selection,bytes,[(offset,type,symbol)])};
syms(obj) = every symbol; own(obj,addr,len) = the function equal to Fable.exe at the address, with the address each reference has there. Env: S, W (lanes/ED7.env)."""
import os,sys,re,struct,glob,subprocess,hashlib,collections
from concurrent.futures import ThreadPoolExecutor
S=os.environ['S']; W=os.environ.get('W',S+'/wt_ed2').rstrip('/')+'/'; L7=S+'/lanes/ED2/n1/w/J/'; K7=S+'/keep/ED6/J/'
EXE=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
_e=struct.unpack_from('<I',EXE,60)[0]; _n=struct.unpack_from('<H',EXE,_e+6)[0]; _o=struct.unpack_from('<H',EXE,_e+20)[0]
SEC=[struct.unpack_from('<IIII',EXE,_e+24+_o+40*i+8) for i in range(_n)]
def rd(va,n):
    v=va-0x400000
    for vs,a,rs,ro in SEC:
        if a<=v<a+max(vs,rs): k=v-a; return EXE[ro+k:ro+min(k+n,rs)] if k<rs else b'\0'*n
    return b''
def cat():
    ps=open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig',errors='replace').read(); d={}
    for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
        kv=dict(re.findall(r"(\w+) *= *'([^']*)'",blk)); a=kv.get('Address','').lower().replace('0x','')
        if a and kv.get('Source'): d[a]=kv
    return d
_C=None
def C():
    global _C
    if _C is None: _C=cat()
    return _C
def flags(a):
    f=C()[a].get('CompilerFlags','') if a in C() else ''
    return [q for q in f.split() if q not in('/O2','/Oy','/W3','-')]
def comp(stage,rows,out,jobs=int(os.environ.get("J7","2")),fl=None):
    stage=stage and os.path.abspath(stage); os.makedirs(out,exist_ok=True); out=os.path.abspath(out); bad=[]
    def one(a):
        s=C()[a]['Source'] if a in C() else None; p=stage and glob.glob(stage+'/rebuild/src/compiled/*/*/*_%s.cpp'%a); p=p[0] if p else W+'rebuild/src/compiled/'+s
        if stage and s and not p.startswith(stage): pass
        env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],C32X_TOOLSET=C()[a].get('Compiler','') if a in C() else '')
        if stage and os.path.isdir(stage+'/rebuild/include'): env['FABLE_HDR_OVERLAY']=stage+'/rebuild/include'
        r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',p,out+'/%s.obj'%a]+(fl or {}).get(a,flags(a)),cwd=W,capture_output=True,text=True,env=env)
        if r.returncode: bad.append((a,(r.stdout+r.stderr)[-700:])); print('COMPILE',a,(r.stdout+r.stderr)[:700])
    with ThreadPoolExecutor(jobs) as ex: list(ex.map(one,rows))
    return bad
def parse(p):
    b=open(p,'rb').read(); m,ns,t,ps,nn,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nn; N={}; sel={}; Y=[]; i=0
    while i<nn:
        o=ps+18*i; x=b[o:o+8]; N[i]=(x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1'); v,s,ty,c,ax=struct.unpack_from('<IhHBB',b,o+8)
        if c==3 and ax and s>0 and v==0 and s not in sel: sel[s]=b[o+18+14]
        else: Y.append((N[i],v,s,c,i))
        i+=1+ax
    R={}; sec={}
    for s in range(1,ns+1):
        q=20+40*(s-1); nm=b[q:q+8].rstrip(b'\0').decode('latin1'); z,r,rr=struct.unpack_from('<III',b,q+16); nr=struct.unpack_from('<H',b,q+32)[0]
        sec[s]=(nm,b[r:r+z] if r else b'',[(struct.unpack_from('<I',b,rr+10*k)[0],struct.unpack_from('<H',b,rr+10*k+8)[0],N[struct.unpack_from('<I',b,rr+10*k+4)[0]]) for k in range(nr)],sel.get(s))
    return Y,sec
def funcs(p):
    Y,sec=parse(p); return {n:(sec[s][3],sec[s][1],sec[s][2]) for n,v,s,c,i in Y if c==2 and s>0 and sec[s][0].startswith('.text')}
def syms(p): return [(n,v,s,c) for n,v,s,c,i in parse(p)[0]]
def own(p,a):
    va=int(a,16); out=[]; Y,sec=parse(p)
    for n,v,s,c,i in Y:
        if s<=0 or c not in(2,3) or not sec[s][0].startswith('.text') or v or n.startswith(('.','$')): continue
        b,R=sec[s][1],sec[s][2]
        if len(b)<1: continue
        x=bytearray(rd(va,len(b))); y=bytearray(b)
        if len(x)!=len(y): continue
        T=[]
        for o,t,r in R:
            if t not in(6,20): continue
            d=struct.unpack_from('<I',x,o)[0]; ad=struct.unpack_from('<I',y,o)[0]; T.append((o,r,(d-ad if t==6 else va+o+4+d-ad)&0xffffffff)); x[o:o+4]=y[o:o+4]=b'\0\0\0\0'
        if x==y: out.append((n,sec[s][3],len(b),T))
    return out
_T=None
def names():
    """{symbol (hash of unnamed namespaces cut): set of addresses} of the tree's tables"""
    global _T
    if _T is None:
        _T=collections.defaultdict(set)
        for f,i,j in(('self_symbols',1,0),('reloc_bindings',0,1)):
            for l in open(W+'rebuild/oracles/%s.tsv'%f,encoding='latin1'):
                q=l.rstrip('\n').split('\t')
                if len(q)>1: _T[ah(q[i])].add(q[j].lower())
    return _T
ah=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
def real(sym):
    m=re.match(r'__real@([0-9a-f]+)$',sym); return bytes.fromhex(m[1])[::-1] if m else None
def refs_ok(T):
    """list of references whose target is not where the tables put the name (or the constant's value is not there)"""
    bad=[]
    for o,r,t in T:
        v=real(r)
        if v is not None:
            if rd(t,len(v))!=v: bad.append((hex(o),r,hex(t),'value'))
            continue
        if r.startswith(('$L','$S','$T','__ehhandler','__except_list','??_C@')): continue
        A=names().get(ah(r))
        if not A or '%08x'%t not in A: bad.append((hex(o),r[:90],'%08x'%t,'tables: '+' '.join(sorted(A or ['no line']))[:60]))
    return bad
nl=lambda r: re.sub(r'^\$([LSTE])\w*\d+','$\\1',ah(r))
def diff(po,pn):
    """functions gone, new, changed from object po to pn"""
    o,n=funcs(po),funcs(pn); k=lambda v:(v[0],v[1],[(x,t,nl(r)) for x,t,r in v[2]]); O={ah(x):o[x] for x in o}; N={ah(x):n[x] for x in n}
    return [x for x in O if x not in N],[x for x in N if x not in O],[x for x in N if x in O and k(N[x])!=k(O[x])],O,N
