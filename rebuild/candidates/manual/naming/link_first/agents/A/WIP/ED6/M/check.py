"""check.py N : N units that need2.py takes from a stored object, compiled again now ? no: their preprocessed text (clang -E) at the stored object's commit against the head, blank lines left out"""
import sys; n=int(sys.argv[1]); src=open('w/M/need2.py').read().split("fl=flags('HEAD')")[0]; exec(src); import random,tempfile,concurrent.futures as cf
H=[l.rstrip('\n').split('\t') for l in open('w/M/units.tsv')]; H=[x for x in H if x[1]=='have']; random.seed(11); T=os.environ['N']+'/w/M/base2/'
def cm(o): return '7f3f7e1130' if '/used/' in o else '4390cc42b0' if '/lp5/' in o else None
H=[x for x in H if cm(x[2]) and changed(cm(x[2]))&reads(P[x[0]])]; print('units with a changed header that holds:',len(H)); H=random.sample(H,n)
for c in {cm(x[2]) for x in H}:
    if not os.path.exists(T+c): os.makedirs(T+c); q=subprocess.Popen(['git','-C',W,'archive',c,'rebuild/include'],stdout=subprocess.PIPE,stderr=subprocess.DEVNULL); subprocess.run(['tar','x','-C',T+c],stdin=q.stdout)
def pp(root,a):
    r=subprocess.run(['clang','-E','-P','-w','-x','c++','-m32','-fms-extensions','-fms-compatibility','-D_MSC_VER=1310','-D_WIN32','-D_M_IX86=600','-I'+root+'/rebuild/include','-I'+root+'/rebuild','-isystem',S+'/wine/vc71rtm/include',W+P[a]],capture_output=True,text=True,errors='replace'); return r.returncode,[' '.join(l.split()) for l in r.stdout.split('\n') if l.strip()]
def one(x): a=pp(T+cm(x[2]),x[0]); b=pp(W.rstrip('/'),x[0]); return x,a[0]|b[0],a[1]==b[1]
t=time.time(); R=list(cf.ThreadPoolExecutor(2).map(one,H)); print('equal',sum(r[2] and not r[1] for r in R),'clang stops',sum(bool(r[1]) for r in R),'differ',[r[0][0] for r in R if not r[2] and not r[1]],'%.0f s'%(time.time()-t))
