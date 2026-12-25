"""patchfile.py KIT PATH NEWFILE: replaces the section of PATH in the kit's patch; the before text is the blob the section names"""
import os,re,sys,subprocess,tempfile
L=os.environ['L']; k,p,n=sys.argv[1:4]; P=L+'/k/%s.patch'%k; t=open(P,newline='').read(); S=re.split(r'(?m)^(?=diff --git )',t); i=[j for j,s in enumerate(S) if ' b/%s\n'%p in s.split('\n',1)[0]+'\n']; assert len(i)==1; i=i[0]
b=re.search(r'(?m)^index ([0-9a-f]+)\.\.',S[i])[1]; r=lambda *a,**k_:subprocess.run(a,capture_output=True,cwd=os.environ['W'],**k_)
o=r('git','cat-file','blob',b).stdout
if not o: sys.exit('blob %s not known'%b)
d=tempfile.mkdtemp(dir=L+'/v12')
for s,c in (('a/',o),('b/',open(n,'rb').read())): q=d+'/'+s+p; os.makedirs(os.path.dirname(q)); open(q,'wb').write(c)
x=subprocess.run(['git','diff','--no-index','--no-prefix','a','b'],cwd=d,capture_output=True).stdout.decode(); subprocess.run(['rm','-rf',d]); assert x.startswith('diff')
S[i]=x; open(P,'w',newline='').write(''.join(S)); print(k,p,'replaced')
