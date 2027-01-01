"""mut.py N [ROW..] : planted mistakes. For each row with a new test N changed lines of its source (fixed seed): a condition turned round, a statement left out, true/false or a number changed.
Compiled with the flags of the kit and run against the row's test. result w/mut/RES.tsv : row, file of the edit, line, old, new, result"""
import sys,os,subprocess,shutil,re,random,collections; sys.path.insert(0,'.')
from base import *
import glob
S=os.environ['S']; n=int(sys.argv[1]); st='w/USED3A/'; U='005c3e91'; WR='005c3e91 005c47d5 005c66b2 005c8176 005c8459 005c9a95'.split()
rows=[a for a in open(st+'rows').read().split() if glob.glob(st+'rebuild/tests/*/*/*_%s_test.cpp'%a)]
if len(sys.argv)>2: rows=sys.argv[2:]
src=lambda a:'rebuild/src/compiled/'+ent[a]['Source']
def muts(t):
    o=[]; L=t.split('\n'); dep=0; com=False
    for i,l in enumerate(L):
        d0=dep; c=re.sub(r'//.*','',l); dep+=c.count('{')-c.count('}')
        if l.startswith(('#','//','struct','class','typedef','template','extern')) or not c.strip() or c.rstrip().endswith('\\'): continue
        if not (l[:1] in ' \t' and d0>0): continue
        m=re.search(r'\bif ?\((.*)\)( \{| return.*;| continue;| break;)?\s*$',c)
        if m: o.append((i,l,c[:m.start(1)]+'!('+m[1]+')'+c[m.end(1):]))
        if re.match(r'\s+[\w:>.\[\]*-]+\(.*\);\s*$',c) and 'return' not in c: o.append((i,l,re.match(r'\s+',l)[0]+';'))
        for a,b in (('return true','return false'),('return false','return true'),(', true)',', false)'),(', false)',', true)'),(' + ',' - '),(' - ',' + '),(' == ',' != '),(' < ',' >= '),('++','--'),(' | ',' & '),('&& ','|| ')):
            if a in c and 'for' not in c: o.append((i,l,c.replace(a,b,1)))
        m=re.search(r'= (\d+\.\d*f|\d+);',c)
        if m: o.append((i,l,c[:m.start(1)]+('7.25f' if 'f' in m[1] else str(int(m[1])+1))+c[m.end(1):]))
    return o
random.seed(7); V=collections.defaultdict(list); um=None
for a in rows:
    f=U if a in WR else a; t=open(st+src(f),encoding='latin1').read(); M=muts(t); random.shuffle(M); seen=set(); k=0
    for i,o,w in M:
        if i in seen: continue
        seen.add(i); V[a].append((f,i,o,w)); k+=1
        if k==n*3: break
res=[]; done=collections.Counter(); ptr=collections.Counter()
os.environ['NAMES1_FLAGS']=os.getcwd()+'/'+st+'flags.tsv'
def text(o): return open(o,'rb').read()
import importlib.util
src_cmp=open(S+'/keep/ED6/cmp3.py').read(); av=sys.argv; sys.argv=['x']; g={}; exec(src_cmp[:src_cmp.index('\nimport re')],g); funcs=g['funcs']; sys.argv=av
body=lambda p:{re.sub(r'\?A0x[0-9a-f]{8}','?A0x',k):v[1] for k,v in funcs(p).items()}
for rnd in range(n*3):
    d='w/mut/'; shutil.rmtree(d+'r',ignore_errors=True); os.makedirs(d,exist_ok=True); D=d+'r/'; shutil.copytree(st+'rebuild',D+'rebuild'); job=[]; used=set()
    for a in rows:
        if done[a]>=n or ptr[a]>=len(V[a]): continue
        f,i,o,w=V[a][ptr[a]]
        if f in used: continue
        used.add(f); ptr[a]+=1; p=D+src(f); L=open(p,encoding='latin1').read().split('\n'); L[i]=w; open(p,'w',encoding='latin1',newline='').write('\n'.join(L)); job.append((a,f,i,o,w))
    if not job: break
    open(D+'rows','w').write('\n'.join(x[0] for x in job)+'\n'); E=dict(os.environ,ED6W=S+'/lanes/ED2/snap')
    subprocess.run(['bash',S+'/keep/ED6/L1/tc.sh',D[:-1]],capture_output=True,env=E)
    ok=[]
    for x in job:
        q=D+'on/obj/%s.obj'%x[0]
        if not os.path.exists(q): continue
        if body(q)==body(st+'on/obj/%s.obj'%x[0]): continue
        ok.append(x)
    T={}
    for x in ok:     # one by one: a planted mistake can make a loop endless
        open(D+'rows','w').write(x[0]+'\n'); open(D+'t.tsv','w').close(); q=subprocess.Popen(['python3','-B','testchk.py',D+'rows',D+'on/obj',D+'t.tsv',D[:-1]],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,start_new_session=True)
        try: q.wait(25)
        except subprocess.TimeoutExpired: os.killpg(q.pid,9); T[x[0]]='NO END (stopped after 25 s)'; continue
        z=open(D+'t.tsv').read().split('\t'); T[x[0]]=z[1] if len(z)>1 else '?'
    for a,f,i,o,w in ok: done[a]+=1; res.append((a,f,str(i+1),o.strip(),w.strip(),T.get(a,'?')))
    print('round',rnd,'jobs',len(job),'changed',len(ok),collections.Counter(x[5] for x in res)); sys.stdout.flush()
    open(d+'RES.tsv','w').write(''.join('\t'.join(x)+'\n' for x in sorted(res)))
