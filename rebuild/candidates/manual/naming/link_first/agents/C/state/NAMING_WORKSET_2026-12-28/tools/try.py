"""try.py ROW [SRC] [--inc DIR] [--flags 'EXTRA'] [--keep OBJ] [--all]
Compiles ROW's source (or the draft SRC) with the row's flags and toolset; DIR is searched before rebuild/include (changed headers: DIR/engine/X.h, DIR/stlport/..).
Prints: OWN equal or different against Fable.exe, then every copy that is used and differs (WRONG), counts of the equal ones, and copies whose name has no home. --all prints the unused wrong ones too.
--flags replaces the row's flags. Nothing outside your own folder is written. One compile at a time per agent."""
import os,sys,re,struct,subprocess,tempfile,argparse
S='/tmp/claude-0/s/912842151751/scratchpad'
if not os.environ.get('CP_ENV'):
    os.execvp('bash',['bash','-c','. %s/tmp1/cps/env.sh; export CP_ENV=1; exec nice -n 15 python3 "$@"'%S,'x',os.path.abspath(__file__)]+[os.path.abspath(a) if os.path.exists(a) else a for a in sys.argv[1:]])
p=argparse.ArgumentParser();p.add_argument('row');p.add_argument('src',nargs='?');p.add_argument('--inc');p.add_argument('--flags');p.add_argument('--keep');p.add_argument('--all',action='store_true');a=p.parse_args()
sys.argv=['x'];import lib;from neqx import read
W=os.environ['W'];r=a.row.lower().replace('0x','').zfill(8);c=lib.cat()[r];src=a.src or W+'/'+lib.src(r);fl=(a.flags if a.flags is not None else c.get('CompilerFlags','')).split()
fl=[f for f in fl if f not in('/O2','/Oy','/W3','none','(none)')]
e=dict(os.environ,C32X_TOOLSET=c.get('Compiler',''),C32X_CC_TIMEOUT='120')
if a.inc:e['FABLE_HDR_OVERLAY']=os.path.abspath(a.inc)
if a.src and not os.path.abspath(src).startswith(W): e['FABLE_HDR_OVERLAY']=os.pathsep.join(x for x in (e.get('FABLE_HDR_OVERLAY'),W+'/rebuild/include') if x)
with tempfile.TemporaryDirectory(dir=S+'/tmp1/cp') as d:
    o=d+'/%s.obj'%r;q=subprocess.run(['python3','-I',W+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',src,o]+fl,capture_output=True,text=True,env=e)
    if q.returncode: print('COMPILE FAILED\n'+q.stdout[-3000:]);sys.exit(2)
    if a.keep: open(a.keep,'wb').write(open(o,'rb').read())
    s,y=read(o);own=lib.selfs().get(r) or dict(l.rstrip('\n').split('\t') for l in open(os.environ['LEAFHOMES'])).get(r)
    m=re.search(r'^// Leaf:\s*(\S+)',open(src,errors='replace').read(),re.M);nm=[x for x in (m and m[1],own) if x];hit=0
    N=lambda n:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',n)
    for x in y:
        if x[1:] and x[2]>0 and x[3]==2 and any(N(x[0])==N(k) or x[0]=='_'+k for k in nm) and s[x[2]][0].startswith('.text'):
            b=bytearray(s[x[2]][1][x[1]:]);f=bytearray(lib.rd(int(r,16),len(b)));g=bytearray(b)
            for k,sn,ty in s[x[2]][2]:
                k-=x[1]
                if k>=0:g[k:k+4]=f[k:k+4]=b'\0'*4
            df=next((i for i in range(len(b)) if g[i]!=f[i]),None);nx=lib.rd(int(r,16)+len(b),1);hit=1
            print('OWN %s %d bytes %s; next byte in Fable.exe %s'%(x[0][:120],len(b),'EQUAL' if df is None else 'DIFFERENT at %x'%df,nx.hex() if nx else '-'));break
    if not hit: print('OWN not found under',nm)
    u=subprocess.run(['python3',S+'/research/gs/uc_count.py','--all',d,r],capture_output=True,text=True,env=e);L=u.stdout.split('\n')
    if 'READ ALL' not in u.stdout: print('READER BROKE OFF',u.stderr[-500:])
    w=[l for l in L if 'USED by' in l and '\t' in l];n=[l for l in L if '\tunused\t' in l];h=[l for l in L if 'NOHOME' in l];q=[l for l in L if l.startswith('EQUAL')]
    print('COPIES equal used %d, equal unused %d, WRONG used %d, wrong unused %d, without a home %d'%(sum(l.endswith(' USED') for l in q),sum(l.endswith('unused') for l in q),len(w),len(n),len(h)))
    for l in w: print('WRONG',l[:420])
    if a.all:
        for l in n+h: print('  ',l[:300])
