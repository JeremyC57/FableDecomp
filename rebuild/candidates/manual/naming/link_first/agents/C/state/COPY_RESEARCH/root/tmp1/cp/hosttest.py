"""hosttest.py HOST DRAFT.cpp [--inc DIR] : compiles every thin row of the host (rows whose source includes the host's source) with the draft in place of the host.
Each must stay EQUAL and may not get more wrong used copies than it has today. DIR = overlay of changed headers. Prints one line per thin row; last line HOSTTEST ok / BAD."""
import sys,os,subprocess,tempfile,shutil,re,collections
S='/tmp/claude-0/s/912842151751/scratchpad';CP=S+'/tmp1/cp/';W=S+'/wt_coord'
sys.path.insert(0,S+'/lanes/CB1/t');os.environ.update(W=W,S=S,FABLE_ROOT=W)
h=sys.argv[1].lower().replace('0x','').zfill(8);dr=os.path.abspath(sys.argv[2]);inc=os.path.abspath(sys.argv[4]) if len(sys.argv)>4 else None
T=[l.split()[1] for l in open(CP+'THIN_HOSTS.tsv') if l.split()[0]==h];n0=collections.Counter(l.split('\t')[0] for l in open(CP+'ALL_WRONG.tsv'))
p=subprocess.run('ls rebuild/src/compiled/*/*/*_%s.cpp'%h,shell=True,cwd=W,capture_output=True,text=True).stdout.split();bad=0
if len(p)!=1:print('host source?',p);sys.exit(1)
with tempfile.TemporaryDirectory(dir=CP) as d:
    os.makedirs(d+'/tu/include');q=d+'/tu/'+p[0][8:];os.makedirs(os.path.dirname(q));shutil.copy(dr,q)
    if inc:shutil.copytree(inc,d+'/tu/include',dirs_exist_ok=True)
    for r in T:
        t=subprocess.run(['python3',CP+'try.py',r,'--inc',d+'/tu/include'],capture_output=True,text=True).stdout.split('\n');o=next((l for l in t if l.startswith('OWN')),'NO OWN '+t[0][:80]);w=sum(l.startswith('WRONG') for l in t)
        ok=' EQUAL' in o and w<=n0.get(r,0);bad+=not ok;print(r,'ok ' if ok else 'BAD','wrong used %d (today %d)'%(w,n0.get(r,0)),'' if ok else o[:160],flush=True)
print('HOSTTEST','BAD' if bad else 'ok',h,len(T),'thin rows');sys.exit(bool(bad))
