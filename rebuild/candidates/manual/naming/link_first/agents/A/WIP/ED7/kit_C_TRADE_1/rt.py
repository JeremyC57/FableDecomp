import os,re,sys,subprocess,glob
W=os.environ['W']+'/'; K=os.environ['L']+'/kit_C_TRADE_1/'; a=sys.argv[1]; cat=open(W+'rebuild/build_candidates.ps1',encoding='latin1').read(); i=cat.index("Address = '%s'"%a); e=cat[i:cat.index('}',i)]
P=re.search(r"PassPattern = '([^']*)'",e)[1]; T=re.search(r"TestSource = '([^']*)'",e)[1]; t=open(K+'tests/%s.cpp'%a).read().replace('@PASS@',P); o=K+'st/rebuild/tests/'+T; os.makedirs(os.path.dirname(o),exist_ok=True); open(o,'w').write(t)
env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],PYTHONPATH=os.environ['KEEP'],FABLE_TEST_INC=K+'st/rebuild')
w=K+'tt/w_'+a; os.makedirs(w,exist_ok=True); f=w+'/in.cpp'
def inc(t):
    while 1:
        m=re.search(r'^#include "(?:\.\./tests/00/5a/)?(CTCInventoryTrade(?:Fixture|Outside|Names)\.h)"\n',t,re.M)
        if not m: return t
        t=t[:m.start()]+open(K+'st/rebuild/tests/00/5a/'+m[1]).read()+t[m.end():]
open(f,'w').write(inc(t))
r=subprocess.run(['nice','-n','10','python3',os.environ['KEEP']+'/runtest.py',sys.argv[2] if len(sys.argv)>2 and sys.argv[2].endswith('.obj') else K+'u.obj',f,P,w],env=env,capture_output=True,text=True); open(w+'/out.txt','w').write(r.stdout+r.stderr); print((r.stdout+r.stderr)[:int(os.environ.get('N','3000'))])
