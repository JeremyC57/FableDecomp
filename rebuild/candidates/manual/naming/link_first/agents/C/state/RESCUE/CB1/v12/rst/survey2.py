# the resting patches on their base, against HEAD: same text? same code (comments and blanks aside)?
import os,re,subprocess
R=os.environ['L']+'/v12/rst/'; W=os.environ['W']; T=os.environ['S']+'/cb1tmp/rstbase'; os.chdir(W)
g=lambda *a:subprocess.run(['git']+list(a),capture_output=True,text=True).stdout
code=lambda t:re.sub(r'\s+',' ',re.sub(r'//[^\n]*','',t)).strip()
import shutil
BASES=['fbdbb63ea5']+['%s^'%c for c in ('015ede468b','ee0c17bcb2','944c35dd26','10e932e3aa')]
for k in ('sim','ip3','bill','sh','qd'):
    pt=open(R+k+'.patch').read(); parts=[x for x in re.split(r'(?m)^(?=diff --git )',pt) if x.startswith('diff')]; n={}
    for x in parts:
        f=re.search(r'^diff --git a/(\S+) ',x)[1]; done=False
        for b in BASES:
            shutil.rmtree(T,ignore_errors=True); os.makedirs(T+'/'+os.path.dirname(f)); t=g('show',b+':'+f)
            if t: open(T+'/'+f,'w').write(t)
            open(R+'one.patch','w').write(x); r=subprocess.run(['git','apply','--unsafe-paths','--directory='+T,R+'one.patch'],capture_output=True,text=True,cwd='/')
            if r.returncode==0: done=True; break
        if not done: v='PATCH BASE NOT FOUND'
        else:
            d=open(T+'/'+f).read(); h=g('show','HEAD:'+f); os.makedirs(R+'draft/'+k,exist_ok=True); open(R+'draft/'+k+'/'+f.replace('/','__'),'w').write(d)
            v='SAME TEXT' if d==h else 'SAME CODE' if code(d)==code(h) else 'CODE DIFFERS' if t!=h else 'NOT LANDED (HEAD = base)'
        n.setdefault(v,[]).append(f.split('/')[-1] if 'include' in f else (re.search(r'([0-9a-f]{8})',f)[1]+('t' if '_test' in f else '')))
    print('==',k)
    for v in n: print('  ',v,len(n[v]),' '.join(n[v]))
