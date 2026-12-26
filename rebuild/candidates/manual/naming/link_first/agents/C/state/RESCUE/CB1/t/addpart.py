"""addpart.py KIT PATH NEWFILE: appends (or replaces) the part HEAD -> NEWFILE for PATH (rebuild/...) in k/KIT.patch"""
import os,re,sys,subprocess,difflib
L=os.environ['L'];S=os.environ['S'];k,f,n=sys.argv[1:]
b=subprocess.run(['git','-C',S+'/wt_coord','show','origin/FullDecomp-C:'+f],capture_output=True).stdout; n=open(n,'rb').read()
h=lambda x: subprocess.run(['git','hash-object','--stdin'],input=x,capture_output=True).stdout.decode()[:10]
D=[q if q.endswith('\n') else q+'\n\\ No newline at end of file\n' for q in difflib.unified_diff(b.decode('latin-1').splitlines(1),n.decode('latin-1').splitlines(1),'a/'+f,'b/'+f)]
x='diff --git a/%s b/%s\nindex %s..%s 100644\n'%(f,f,h(b),h(n))+''.join(D)
p=L+'/k/%s.patch'%k; P=re.split(r'(?m)^(?=diff --git )',open(p,encoding='latin-1',newline='').read()); i=[j for j,y in enumerate(P) if y.startswith('diff --git a/'+f+' ')]
if i: P[i[0]]=x
else: P.append(x)
open(p,'w',encoding='latin-1',newline='').write(''.join(P)); print(k,f,'replaced' if i else 'added')
