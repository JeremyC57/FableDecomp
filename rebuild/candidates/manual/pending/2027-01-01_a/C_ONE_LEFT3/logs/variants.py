"""variants.py PART FILE : wrong variants of rows against their tests. FILE (python): V=[(row, name, old, new[, header]), ..]; with a header the edit is made in the variant tree's copy of that header (a round of its own per edit); each must compile and be rejected. Writes w/PART/VARIANTS.txt"""
import sys,os,subprocess,shutil; sys.path.insert(0,'.')
from base import *
part,f=sys.argv[1:3]; ns={}; exec(open(f).read(),ns); st='w/%s/'%part; out=[]
rounds=collections.defaultdict(list); seen=collections.Counter()
for v in ns['V']:
    if len(v)==5: rounds['h%s'%(v[2:],)].append(v)
    else: rounds['r%02d'%seen[v[0]]].append(v); seen[v[0]]+=1
for k,L in sorted(rounds.items()):
    d='w/var/'; shutil.rmtree(d,ignore_errors=True); shutil.copytree(st+'rebuild',d+'rebuild'); rows=[]
    if k[0]=='h': os.rename(d+'rebuild/include',d+'inc'); subprocess.check_call(['cp','-rs',W+'rebuild/include',d+'rebuild/include']); subprocess.check_call(['cp','-r','--remove-destination',d+'inc/.',d+'rebuild/include'])   # the whole tree: a header of HEAD's folder takes its neighbours from there
    for a,n,o,w,*h in L:
        p=d+('rebuild/include/'+h[0] if h else 'rebuild/src/compiled/'+ent[a]['Source']); rows.append(a)
        if h and len(rows)>1: continue
        if h and not os.path.exists(p): os.makedirs(os.path.dirname(p),exist_ok=True); shutil.copyfile(W+p[len(d):],p)
        x=open(p,encoding='latin1').read(); assert x.count(o)==1,(a,n,x.count(o)); os.remove(p); open(p,'w',encoding='latin1').write(x.replace(o,w))
    open(d+'rows','w').write('\n'.join(rows)+'\n')
    r=subprocess.run(['python3','-B','sample.py',d+'rows',d,d+'o'],capture_output=True,text=True); 
    if r.stdout.strip(): print(r.stdout[-1500:])
    subprocess.run(['python3','-B','testchk.py',d+'rows',d+'o/obj',d+'t.tsv',d[:-1]],capture_output=True,text=True)
    T=dict(l.split('\t')[:2] for l in open(d+'t.tsv'))
    for a,n,o,w,*h in L: out.append((a,n,T.get(a,'?')))
open(st+'VARIANTS.txt','w').write(''.join('\t'.join(x)+'\n' for x in out))
for x in out: print(*x,'' if x[2] in ('FAIL with object','FAIL alone') else '<<<<')
