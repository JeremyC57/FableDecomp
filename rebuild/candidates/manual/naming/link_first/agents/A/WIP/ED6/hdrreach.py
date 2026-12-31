import os,re,glob,subprocess,collections,sys
from concurrent.futures import ThreadPoolExecutor
D=sys.argv[1]; stub=os.environ['S']+'/stubinc_equiv'
ch=set(open('/tmp/ed6_ch.txt').read().split()); M=open(D+'/missed.txt').read().split(); I=collections.defaultdict(list)
for d in('rebuild/src/compiled','rebuild/tests'):
    for p in glob.glob(d+'/**/*.cpp',recursive=True):
        m=re.search(r'_([0-9a-f]{8})(_test)?\.cpp$',p)
        if m: I[m[1]].append(p)
def f(a):
    hit=set(); err=0
    for p in I[a]:
        r=subprocess.run(['cpp','-P','-H','-o','/dev/null','-nostdinc','-undef','-D_MSC_VER=1310','-D_M_IX86=600','-D_WIN32','-x','c++','-I',D+'/new','-idirafter',os.path.abspath('rebuild/include'),'-idirafter',stub,p],capture_output=True,text=True,errors='replace')
        hit|={os.path.basename(l.split()[-1]) for l in r.stderr.split('\n') if l.startswith('.')}&ch; err|=bool(re.search(r'(fatal )?error:',r.stderr))
        e=re.findall(r'.*error:.*',r.stderr)
        if e: E[re.sub(r'.*error:','',e[0])[:80]]+=1
    return a,hit,err
E=collections.Counter()
R=list(ThreadPoolExecutor(3).map(f,M)); c=collections.Counter(h for _,x,_ in R for h in x); print(dict(c)); print('none',sum(not x for _,x,_ in R),'err',sum(bool(e) for *_,e in R),'none and err',sum(bool(e) and not x for _,x,e in R)); print(E.most_common(6))
print([a for a,x,e in R if e and not x][:5])
