"""trim.py ROW..: takes out one #define FABLE_RETAIL_* / one #include after the other of src/ROW.cpp; a line goes when the object stays the same in code, data, tables, names and selections. trial4.lock per row"""
import sys,os,re,subprocess,fcntl
L='SCRATCH/lanes/CD2/'; B=L+'x24/'
os.environ['FABLE_HDR_OVERLAY']=B+'t/rebuild/include'; sys.path[:0]=[L+'tree/tools/decomp_pipeline',L+'tree/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',L+'x5']
import verify_and_land as V, decl_check as DC, threading, signal
env=V.env(); F=dict(l.rstrip('\n').split('\t') for l in open(B+'flags.tsv')); W=B+'tt/'
def slay():
    for l in subprocess.run(['ps','-eo','pid,args'],capture_output=True,text=True).stdout.split('\n'):
        if 'cl.exe' in l and 'x24\\tt\\' in l: os.kill(int(l.split()[0]),signal.SIGTERM)
def text(p):
    s,y=DC.read(p); nm=lambda j:y[j]['name']
    return sorted((str(q.get('leader') or q['name']),str(q.get('sel')),bytes(q['raw']),tuple((o,re.sub(r'\?A0x[0-9a-f]+','?A0x',nm(j)) if not re.match(r'\$|\.',nm(j)) else '',t) for o,j,t in q['rel'])) for q in s if str(q['name'])[:5] in('.text','.rdat','.data','.xdat','.bss'))
def cc(t,r):
    f=W+r+'.cpp'; o=W+r+'.obj'; open(f,'w',encoding='latin-1').write(t); os.path.exists(o) and os.unlink(o)
    w=threading.Timer(6,slay); w.start()
    try: V.cl(['/nologo','/c',*F[r].split(),'/Fo'+o,f],env)
    except Exception: pass
    finally: w.cancel()
    try: return text(o)
    except Exception: return None
for n_,r in enumerate(sys.argv[1:]):
    if n_%5==0:
        if n_: lk.close(); import time; time.sleep(3)
        lk=open('SCRATCH/lanes/trial4.lock'); fcntl.flock(lk,fcntl.LOCK_EX)   # eight rows a turn
    t=open(B+'src/%s.cpp'%r,encoding='latin-1').read().split('\n'); z=cc('\n'.join(t),r); out=[]
    if z is None: print(r,'NO OBJECT'); continue
    c=[i for i,l in enumerate(t) if re.match(r'#define FABLE_\w+\s*(//.*)?$',l)]
    i=0
    # first halves, then single lines
    def go(ix):
        global t
        if not ix: return
        n=[None if k in ix else l for k,l in enumerate(t)]
        if cc('\n'.join(l for l in n if l is not None),r)==z:
            for k in ix: out.append(t[k]); t[k]=None
            t2=t; return
        if len(ix)>1: go(ix[:len(ix)//2]); go(ix[len(ix)//2:])
    _j='\n'.join
    class _T(list): pass
    def join(): return '\n'.join(l for l in t if l is not None)
    # cc on a list with holes
    _go=go
    def go(ix):
        if not ix: return
        s='\n'.join(l for k,l in enumerate(t) if l is not None and k not in ix)
        if cc(s,r)==z:
            for k in ix: out.append(t[k]); t[k]=None
            return
        if len(ix)>1: go(ix[:len(ix)//2]); go(ix[len(ix)//2:])
    go(c); 
    s=join(); assert cc(s,r)==z,r; open(B+'src/%s.cpp'%r,'w',encoding='latin-1').write(s)
    print(r,'kept',len(c)-len(out),'out',len(out),[x.replace('#define FABLE_RETAIL_','').replace('#include ','')[:45] for x in out],flush=True)
