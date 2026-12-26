# k/C_BANK_CLASS_2.patch = base/ (HEAD + the three kits before it) v new/; git style, no index lines
import os,subprocess,re
X=os.environ['L']+'/v12/kb2'; o=[]; F=[]
for r,_,fs in os.walk(X+'/base/rebuild'):
    for f in fs:
        p=os.path.join(r,f); q=p.replace('/base/','/new/',1); n=p[len(X+'/base/'):]
        if not os.path.exists(q): F.append((n,1)); continue
        if os.stat(p).st_ino!=os.stat(q).st_ino and open(p,'rb').read()!=open(q,'rb').read(): F.append((n,0))
for n,gone in sorted(F):
    d=subprocess.run(['git','diff','--no-index','--no-prefix','base/'+n,'/dev/null' if gone else 'new/'+n],cwd=X,capture_output=True).stdout.decode('latin-1')
    d=re.sub(r'(?m)^index .*\n','',d,count=1); d=re.sub(r'^diff --git .*',lambda m:'diff --git a/%s b/%s'%(n,n),d,count=1); d=re.sub(r'(?m)^--- .*$',lambda m:'--- a/'+n,d,count=1)
    d=re.sub(r'(?m)^\+\+\+ .*$',lambda m:'+++ '+('/dev/null' if gone else 'b/'+n),d,count=1); o.append(d)
open(os.environ['L']+'/k/C_BANK_CLASS_2.patch','w',encoding='latin-1',newline='').write(''.join(o)); print('parts',len(o),'gone',[n for n,g in F if g])
