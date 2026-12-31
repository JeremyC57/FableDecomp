#!/usr/bin/env python3
"""prove.py: compiles rows at HEAD and with a changed text, compares the two objects and reads every call of the row's own function in Fable.exe.
Use (after env1.sh):   python3 -B prove.py head ROWS.txt            objects of HEAD, summary in sum_head.pkl (kept, taken again while text, headers and flags are the same)
                       python3 -B prove.py new STAGE ROWS.txt OUT.pkl  STAGE = tree with the changed files (rebuild/src/compiled/.., rebuild/include/..)
As a module: head(rows) -> {row: Sum}; new(stage, rows) -> {row: Sum}; compare(h, n) -> verdict.
Sum = dict(secs=[(section name, bytes, ((offset, type, symbol), ..), (symbols defined there: (name, value, class))), ..], err=text of the compiler).
Verdicts: NAME_ONLY (every byte, every relocation place equal, only symbol names differ), SAME, OWN_EQUAL (own function equal, another function or copy differs), DIFF, ERR.
At most two compiler runs at a time (NAMES1_JOBS), 16 files a run; a run that hangs is ended by its time limit and its files are tried one by one."""
import os,sys,re,struct,hashlib,pickle,time,subprocess,shutil,signal
from concurrent.futures import ThreadPoolExecutor
sys.dont_write_bytecode=True
from base import *
os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]
sys.path.insert(0,W+'tools/decomp_pipeline')
import verify_and_land as V
JOBS=int(os.environ.get('NAMES1_JOBS','2')); T=HERE+os.environ.get('NAMES1_T','t')+'/'; os.makedirs(T,exist_ok=True); FARM=T+'farm/'; OBJ=T+'obj/'
def wine(args,inc,lim):
    e=dict(V.env()); vc=V.wpath(V.VC/'include'); e['INCLUDE']=';'.join([vc]+[V.wpath(x) for x in inc])
    p=subprocess.Popen(['nice','-n','19']+([V.WINE] if V.WINE else [])+[str(V.CL_EXE)]+V.tool_args(args),stdout=subprocess.PIPE,stderr=subprocess.STDOUT,env=V.toolset_env(e),text=True,errors='replace',start_new_session=True)
    try: o,_=p.communicate(timeout=lim); return p.returncode,o
    except subprocess.TimeoutExpired:
        reap(next(x[3:] for x in args if x.startswith('/Fo'))); 
        try: os.killpg(p.pid,signal.SIGKILL)
        except OSError: pass
        try: o,_=p.communicate(timeout=5)
        except Exception: o=''
        return 124,'\1\n'+(o or '')
import itertools
CNT=itertools.count()
def reap(o):
    """a cl.exe that hangs outlives its loader: end those whose command line names my object folder, by number"""
    for p in os.listdir('/proc'):
        if p.isdigit():
            try: x=open('/proc/%s/cmdline'%p,'rb').read()
            except OSError: continue
            if b'cl.exe' in x[:300] and (o.rstrip('/').split('/')[-1]+'/').encode() in x.replace(b'\\',b'/'):
                try: os.kill(int(p),signal.SIGKILL)
                except OSError: pass
from pathlib import Path
def flags(a,cat=None):
    k=os.environ.get('NAMES1_FLAGS')           # sample.py on a stage whose rows change their catalog flags
    if cat is None and k and os.path.exists(k): cat=dict(l.rstrip('\n').split('\t') for l in open(k))
    f=(cat or {}).get(a) or ent[a].get('CompilerFlags','') if a in ent else ''
    return tuple(q for q in f.split() if q not in('/O2','/Oy','/W3','-'))
def read(p):
    b=open(p,'rb').read(); ns=struct.unpack_from('<H',b,2)[0]; sp,ny=struct.unpack_from('<II',b,8); st=sp+18*ny; N={}; i=0; sec={}
    while i<ny:
        o=sp+18*i; q=b[o:o+8]; n=b[st+struct.unpack('<I',q[4:])[0]:].split(b'\0',1)[0] if q[:4]==b'\0\0\0\0' else q.rstrip(b'\0'); N[i]=n.decode('latin1')
        s=struct.unpack_from('<h',b,o+12)[0]
        if s>0 and not N[i].startswith('.'): sec.setdefault(s,[]).append((N[i],struct.unpack_from('<I',b,o+8)[0],b[o+16]))
        i+=1+b[o+17]
    out=[]
    for k in range(ns):
        h=20+40*k; nm=b[h:h+8].rstrip(b'\0').decode('latin1'); sz,ptr,rp=struct.unpack_from('<III',b,h+16); nr=struct.unpack_from('<H',b,h+32)[0]; ch=struct.unpack_from('<I',b,h+36)[0]
        if nm in('.drectve','.debug$S','.debug$T','.debug$F'): continue
        raw=b[ptr:ptr+sz] if ptr else b'\0'*0+sz.to_bytes(4,'little')
        out.append((nm,raw,tuple((struct.unpack_from('<I',b,rp+10*j)[0],struct.unpack_from('<H',b,rp+10*j+8)[0],N[struct.unpack_from('<I',b,rp+10*j+4)[0]]) for j in range(nr)),tuple(sorted(sec.get(k+1,[]))),bool(ch&0x1000)))
    return out
INCRE=re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+)"',re.M)
def text(p): return open(p,encoding='latin1',newline='').read()
def missing(p,inc,seen):
    """#include lines of p (one level) that find nothing"""
    o=[]
    for h in INCRE.findall(text(p)):
        if not any(os.path.exists(os.path.join(d,h)) for d in [os.path.dirname(p)]+inc): o.append(h)
    return o
def compile_all(J,inc,tag,cat=None):
    """J: {row: path}. -> {row: Sum}"""
    R={}; G=collections.defaultdict(list); O=OBJ+tag+'/'; os.makedirs(O,exist_ok=True)
    for a,p in J.items():
        m=missing(p,inc,{}); x=re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'','',text(p),flags=re.S)
        if m: R[a]=dict(secs=None,err='missing header '+', '.join(m)); continue
        G[flags(a,cat),ent[a].get('Compiler','') if a in ent else ''].append(a)
    Q=[(k,v[i:i+16]) for k,v in G.items() for i in range(0,len(v),16)]
    def one(k,v,lim):
        O=OBJ+tag+'/o%d_%d/'%(os.getpid(),next(CNT)); os.makedirs(O,exist_ok=True)
        ob={a:O+os.path.basename(J[a])[:-4]+'.obj' for a in v}
        for p in ob.values():
            if os.path.exists(p): os.remove(p)
        g=V.BASE_FLAGS+list(k[0]); rc,o=wine(['/nologo','/c']+g+V.row_defines(g)+['/Fo'+O]+[J[a] for a in v],inc,lim)
        return ob,o
    def job(q):
        while os.getloadavg()[0]>16: time.sleep(5)
        k,v=q; 
        if k[1]:                                                            # another toolset: through cc.py
            for a in v:
                p=O+a+'.obj'; r=subprocess.run(['nice','-n','19','python3','-I',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',J[a],p]+list(k[0]),capture_output=True,text=True,cwd=W,env=dict(os.environ,C32X_TOOLSET=k[1],FABLE_HDR_OVERLAY='' if inc[0].startswith(W) else inc[0],C32X_CC_TIMEOUT='40'))
                R[a]=dict(secs=read(p),err='') if os.path.exists(p) else dict(secs=None,err=r.stdout[-300:]); 
                if os.path.exists(p): os.remove(p)
            return
        ob,o=one(k,v,15+2*len(v))
        while o.startswith('\1'):                                               # the time limit: the last file cl named hangs; the others again without it
            z=[l.strip().lower() for l in o.split('\n') if l.strip().lower().endswith('.cpp')]; h=[a for a in v if z and os.path.basename(J[a]).lower()==z[-1]] or v[:1]
            print('cl hangs on',h[0],flush=True); R[h[0]]=dict(secs=None,err='cl hangs'); shutil.rmtree(os.path.dirname(ob[h[0]]),ignore_errors=True); v=[a for a in v if a!=h[0]]
            if not v: return
            ob,o=one(k,v,15+2*len(v))
        names_={os.path.basename(J[a]).lower() for a in v}
        left=[a for a in v if not os.path.exists(ob[a])]; OX={}
        for a in left:
            bn=os.path.basename(J[a]).lower(); T_=o.split('\n'); i0=next((i for i,l in enumerate(T_) if l.strip().lower()==bn),None); o2=''
            if i0 is not None:                                                  # cl prints each file's name before its messages
                for l in T_[i0+1:]:
                    if l.strip().lower() in names_: break
                    o2+=l+'\n'
            if ' error ' not in o2:
                if len(v)>1: ob2,o2=one(k,[a],12); OX[a]=ob2[a]
                else: o2=o
            if not os.path.exists(ob[a]) and os.path.exists(OX.get(a,'')): ob[a]=OX[a]
            if not os.path.exists(ob[a]): R[a]=dict(secs=None,err=' // '.join(re.sub(r'^.*[\\/]','',l)[:230] for l in o2.split('\n') if 'error' in l)[:700] or 'no object '+o2[-200:])
        for a in v:
            if os.path.exists(ob[a]):
                try: R[a]=dict(secs=read(ob[a]),err='')
                except Exception as x: R[a]=dict(secs=None,err='unreadable '+repr(x))
                os.remove(ob[a])
        for x in {os.path.dirname(p) for p in list(ob.values())+list(OX.values())}: shutil.rmtree(x,ignore_errors=True)
    with ThreadPoolExecutor(JOBS) as X: list(X.map(job,Q))
    return R
def src(a): return 'rebuild/src/compiled/'+ent[a]['Source']
def head(rows):
    f=HERE+'sum_head.pkl'; C=pickle.load(open(f,'rb')) if os.path.exists(f) else {}
    todo={a:W+src(a) for a in rows if a not in C}
    L=sorted(todo); 
    for i in range(0,len(L),160):
        C.update(compile_all({a:todo[a] for a in L[i:i+160]},[W+'rebuild/include'],'h')); pickle.dump(C,open(f+'.n','wb')); os.replace(f+'.n',f); print('head',min(i+160,len(L)),len(L),time.strftime('%H:%M:%S'),flush=True)
    return {a:C[a] for a in rows}
def farm(stage):
    """include tree of HEAD by links, the stage's headers laid over it; the stage's sources and every source that one of them includes"""
    lst=T+'farm.lst'
    if not os.path.exists(FARM+'rebuild/include/.ok'):
        shutil.rmtree(FARM,ignore_errors=True); os.makedirs(FARM+'rebuild'); subprocess.check_call(['cp','-rs',W+'rebuild/include',FARM+'rebuild/include']); open(FARM+'rebuild/include/.ok','w').close()
    else:                                                                        # headers of the stage before go back to HEAD's
        for r in (open(lst).read().split('\n') if os.path.exists(lst) else []):
            if r:
                if os.path.lexists(FARM+r): os.remove(FARM+r)
                if os.path.exists(W+r): os.symlink(W+r,FARM+r)
    shutil.rmtree(FARM+'rebuild/src',ignore_errors=True); os.makedirs(FARM+'rebuild/src/compiled')
    open(lst,'w').write('\n'.join(os.path.relpath(os.path.join(d,f),stage) for d,_,fs in os.walk(stage+'/rebuild/include') for f in fs))
    for d,_,fs in os.walk(stage+'/rebuild'):
        for f in fs:
            p=os.path.join(d,f); q=FARM+os.path.relpath(p,stage)
            os.makedirs(os.path.dirname(q),exist_ok=True)
            if os.path.lexists(q): os.remove(q)
            os.symlink(os.path.abspath(p),q)
def new(stage,rows,cat=None):
    if cat is None and os.path.exists(stage+'/flags.tsv'): cat=dict(l.rstrip('\n').split('\t') for l in open(stage+'/flags.tsv'))          # rows whose catalog flags change in the kit
    farm(stage); J={}
    def need(p):
        for h in INCRE.findall(text(p)):
            if h.startswith('../src/compiled/'):
                q=FARM+'rebuild/'+h[3:]
                if not os.path.lexists(q) and os.path.exists(W+'rebuild/'+h[3:]): os.makedirs(os.path.dirname(q),exist_ok=True); os.symlink(W+'rebuild/'+h[3:],q)
                if os.path.lexists(q): need(q)
    for a in rows:
        q=FARM+src(a)
        if not os.path.lexists(q): os.makedirs(os.path.dirname(q),exist_ok=True); os.symlink(W+src(a),q)
        need(q); J[a]=q
    R={}; L=sorted(J)
    for i in range(0,len(L),160):
        R.update(compile_all({a:J[a] for a in L[i:i+160]},[FARM+'rebuild/include'],'n',cat)); print('new',min(i+160,len(L)),len(L),time.strftime('%H:%M:%S'),flush=True)
    return R
# ---- Fable.exe
_b=open(os.environ['FABLE_EXE'],'rb').read(); _pe=struct.unpack_from('<I',_b,60)[0]; _so=_pe+24+struct.unpack_from('<H',_b,_pe+20)[0]
SEC=[struct.unpack_from('<IIII',_b,_so+40*i+8) for i in range(struct.unpack_from('<H',_b,_pe+6)[0])]
def exe(a,n):
    for vs,va,rs,rp in SEC:
        if va+0x400000<=a<va+0x400000+rs: return _b[rp+a-0x400000-va:rp+a-0x400000-va+n]
def func(sm,name):
    """(bytes, [(offset, type, symbol)]) of the function `name`"""
    for nm,raw,rel,sy,cd in sm['secs'] or ():
        for n,v,cl in sy:
            if n==name:
                e=min([x[1] for x in sy if x[1]>v and not x[0].startswith('$')]+[len(raw)]); return raw[v:e],[(o-v,t,s) for o,t,s in rel if v<=o<e]
def retail(a,f):
    """own function against Fable.exe -> (bytes equal, [(offset, symbol, target address)])"""
    x,rel=f; y=exe(int(a,16),len(x)) or b''; z=bytearray(x); out=[]
    if len(y)<len(x): return False,[]
    for o,t,s in rel:
        v=struct.unpack_from('<I',y,o)[0]; ad=struct.unpack_from('<I',x,o)[0]; z[o:o+4]=y[o:o+4]
        out.append((o,s,'%08x'%((int(a,16)+o+4+v-ad if t==0x14 else v-ad)&0xffffffff)))
    return bytes(z)==y,out
def compare(h,n):
    if n['secs'] is None: return 'ERR',{},n['err']
    if h['secs'] is None: return 'ERR',{},'HEAD: '+h['err']
    k=lambda s:(s[0],s[1],tuple((o,t) for o,t,_ in s[2]),tuple(sorted((v,c) for _,v,c in s[3])),s[4])
    A,B=h['secs'],n['secs']; ka,kb=[k(s) for s in A],[k(s) for s in B]
    if ka!=kb:
        if sorted(ka)==sorted(kb):
            o=sorted(range(len(A)),key=lambda i:(ka[i],[r[2] for r in A[i][2]])); p=sorted(range(len(B)),key=lambda i:(kb[i],[r[2] for r in B[i][2]])); A=[A[i] for i in o]; B=[B[i] for i in p]
        else: return 'DIFF',{},'sections %d -> %d'%(len(A),len(B))
    M=collections.defaultdict(set)
    for s,t in zip(A,B):
        for x,y in list(zip([r[2] for r in s[2]],[r[2] for r in t[2]]))+list(zip([q[0] for q in sorted(s[3],key=lambda q:q[1:])],[q[0] for q in sorted(t[3],key=lambda q:q[1:])])):
            if x!=y and not(x[:1]=='$' and y[:1]=='$'): M[x].add(y)
    return ('NAME_ONLY' if M else 'SAME'),M,''
if __name__=='__main__':
    m=sys.argv[1]
    if m=='head': head(open(sys.argv[2]).read().split())
    else: pickle.dump(new(sys.argv[2],open(sys.argv[3]).read().split()),open(sys.argv[4],'wb'))
