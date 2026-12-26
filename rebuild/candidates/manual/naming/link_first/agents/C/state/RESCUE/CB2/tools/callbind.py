"""callbind.py OUTDIR HOME.. : which name does every landed row that calls or jumps to HOME bind at HEAD?  The rows are compiled from the clean tree wt_cb2_h
(run it under trial.lock); the relocation that stands at the call site in Fable.exe is read. No census is used."""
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
for h in sys.argv[2:]:
    t=subprocess.run(['python3',L+'tools/callsites.py',h],capture_output=True,text=True).stdout
    sites=re.findall(r'at ([0-9a-f]{8}) row in front ([0-9a-f]{8}) \+(\S+)',t); B=collections.defaultdict(set); und=[]
    for at,row,off in sites:
        if row not in ent: und.append(at); continue
        o=obj(row)
        if not o: und.append(at); continue
        x=subprocess.run(['python3',L+'tools/eqretail.py',o,row,'.'],capture_output=True,text=True).stdout.split('\n'); hit=0; cur=''
        for l in x:
            if not l.startswith('   '): cur=l.split(' ')[0]; continue
            q=l.split()
            if cur and (selfn.get(row) or '-').startswith(cur) and int(q[0],16)+int(row,16)==int(at,16)+1: B[q[3]].add(row); hit=1
        if not hit: und.append(at+'/'+row)
    print('HOME',h,selfn.get(h),'sites',len(sites))
    for n in sorted(B,key=lambda n:-len(B[n])): print('  BINDS',len(B[n]),n,' '.join(sorted(B[n])))
    print('  NOT READ',len(und),' '.join(und)); sys.stdout.flush()
print('CALLBIND DONE')
