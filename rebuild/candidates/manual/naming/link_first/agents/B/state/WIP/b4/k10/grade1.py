"""grade.py ADDR.. : grade k10/r/<addr>.cpp and the landed source with the row's catalog flags in w2; NEQ copies new against HEAD are marked"""
import os,re,subprocess,sys
from concurrent.futures import ThreadPoolExecutor
S=os.environ['S'];R=os.environ['FABLE_ROOT'];K=S+'/p9_b4/k10';LT='tools/decomp_pipeline/linux_lane/lane_tools'; os.chdir(R)
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); C={}
for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",m[1])); C[kv.get('Address')]=kv
NF=dict(l.rstrip('\n').split('\t')[:2] for l in open(K+'/flags.tsv') if '\t' in l)
def g(a,p,t):
    w=K+'/g/%s_%s'%(a,t); os.makedirs(w,exist_ok=True); fl=[f for f in (NF[a] if t=='n' and a in NF else C[a].get('CompilerFlags','')).split() if f not in('/O2','/Oy','/W3')]
    q=w+'/'+a+'.cpp'; open(q,'w').write(subprocess.run(['git','show','HEAD:'+p],capture_output=True).stdout.decode('utf-8','replace') if t=='h' else open(p).read())
    try: r=subprocess.run([S+'/sr/flock_probe','nice','-n','10','python3','-B',LT+'/pk_all/one.py',q,a,w]+fl,capture_output=True,text=True,timeout=110); o=r.stdout+r.stderr
    except subprocess.TimeoutExpired: o='grade TIMEOUT'
    open(w+'/out','w').write(o); m=re.search(r'^grade (\S+)',o,re.M); er=re.search(r'error C\d+.*|Cannot open.*',o)
    return (m[1] if m else 'NONE'),{l.split()[-1] for l in o.split('\n') if re.match(r'\s+NEQ',l)},(er[0][:140] if er else '')
def one(a):
    n=g(a,K+'/r/%s.cpp'%a,'n'); h=g(a,'rebuild/src/compiled/'+C[a]['Source'],'h'); return a,n,h,C[a].get('CompilerFlags','')
with ThreadPoolExecutor(int(os.environ.get("J","1"))) as x:
    for a,n,h,f in x.map(one,sys.argv[1:]): print(a,'new',n[0],'| head',h[0],'| flags',f,'| NEQ gained',sorted(n[1]-h[1]) or '-','| NEQ kept',len(n[1]&h[1]),n[2],flush=True)
