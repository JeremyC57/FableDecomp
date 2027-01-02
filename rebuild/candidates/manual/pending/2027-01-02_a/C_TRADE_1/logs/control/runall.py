"""runall.py OBJ [ROW ..] : runs the recorded tests (rec/, for the start-up and exit rows tests/) on the object; writes them into st/"""
import os,re,sys,subprocess
W=os.environ['W']+'/'; K=os.environ['L']+'/kit_C_TRADE_1/'; cat=open(W+'rebuild/build_candidates.ps1',encoding='latin1').read()
H=K+'st/rebuild/tests/00/5a/'
def inc(t):
    while 1:
        m=re.search(r'^#include "(?:\.\./tests/00/5a/)?(CTCInventoryTrade(?:Fixture|Outside|Names)\.h)"\n',t,re.M)
        if not m: return t
        t=t[:m.start()]+open(H+m[1]).read()+t[m.end():]
def info(a):
    i=cat.index("Address = '%s'"%a); e=cat[i:cat.index('}',i)]; return re.search(r"TestSource = '([^']*)'",e)[1],re.search(r"PassPattern = '([^']*)'",e)[1]
def text(a):
    p=K+'rec/%s.cpp'%a; p=p if os.path.exists(p) else K+'tests/%s.cpp'%a; T,P=info(a); return open(p).read().replace('@PASS@',P),T,P
def run(a,obj,w):
    t,T,P=text(a); os.makedirs(w,exist_ok=True); open(w+'/in.cpp','w').write(inc(t)); return subprocess.run(['nice','-n','10','python3',os.environ['KEEP']+'/runtest.py',obj,w+'/in.cpp',P,w],env=dict(os.environ,OUT='600'),capture_output=True,text=True).stdout.strip()
ROWS=[l.split()[0] for l in open(K+'leaf.txt')]+[x for l in open(K+'strings_28.tsv') if l.startswith('0121') for x in l.split('\t')[:2]]
if __name__=='__main__':
    n=0
    for a in sys.argv[2:] or ROWS:
        t,T,P=text(a); assert '@LOG@' not in t; o=K+'st/rebuild/tests/'+T; os.makedirs(os.path.dirname(o),exist_ok=True); open(o,'w').write(t); r=run(a,sys.argv[1],K+'tt/all'); n+=r.startswith('PASS')
        if not r.startswith('PASS'): print(a,r)
    print(n,'pass of',len(sys.argv[2:] or ROWS))
