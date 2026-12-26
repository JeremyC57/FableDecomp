"""defscan.py OUTDIR ROWSFILE REGEX : which landed objects (HEAD, compiled from the clean tree wt_cb2_h; run it under trial.lock) define or refer to a symbol. Result OUTDIR/defscan.tsv (row, def/ref, symbol)."""
import re,sys,os,subprocess,json,collections
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; W=S+'wt_cb2_h'; O=sys.argv[1]; os.makedirs(O,exist_ok=True)
sys.path[:0]=[W+'/tools/decomp_pipeline/linux_lane/lane_tools/'+x for x in ('naming_batch','coordinator')]; os.chdir(W)
if subprocess.run(['git','status','--porcelain','--untracked-files=no'],capture_output=True,text=True).stdout.strip(): sys.exit('CALLBIND tree not clean')
import census_pairs as CP
ent=CP.catalog(W); selfn={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: selfn[q[0]]=q[1]
CC=W+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py'
def obj(a):
    o=O+'/%s.head.obj'%a
    if not os.path.exists(o):
        f=[x for x in ent[a].get('CompilerFlags','').split() if x not in('/O2','/Oy','/W3')]
        r=subprocess.run(['python3','-I',CC,W+'/rebuild/src/compiled/'+ent[a]['Source'],o]+f,capture_output=True,text=True,cwd=W,timeout=300,env=dict(os.environ,FABLE_ROOT=W,W=W,FABLE_REPO=W))
        if not os.path.exists(o): print('NOT COMPILED',a,(r.stdout+r.stderr)[-200:].replace('\n',' '),flush=True); return None
    return o
X=re.compile(sys.argv[3]); R=open(sys.argv[2]).read().split(); w=open(O+'/defscan.tsv','a'); done={l.split('\t')[0] for l in open(O+'/defscan.tsv')}; n=0
for a in R:
    if a in done: continue
    if a not in ent: w.write(a+'\tnorow\t\n'); continue
    o=obj(a)
    if not o: w.write(a+'\tnotcompiled\t\n'); continue
    for l in subprocess.run(['llvm-objdump','-t',o],capture_output=True,text=True).stdout.splitlines():
        m=re.match(r'\[ *\d+\]\(sec +(-?\d+)\).* (\S+)$',l)
        if m and X.search(m[2]): w.write('%s\t%s\t%s\n'%(a,'ref' if m[1]=='0' else 'def',m[2]))
    w.write(a+'\tread\t\n'); w.flush(); os.remove(o); n+=1
print('DEFSCAN DONE',n)
