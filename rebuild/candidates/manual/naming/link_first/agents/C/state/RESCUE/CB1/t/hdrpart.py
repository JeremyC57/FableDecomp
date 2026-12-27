"""hdrpart.py KIT BASEFILE NEWFILE HEADER: writes the part of k/KIT.patch for rebuild/include/HEADER again as BASEFILE -> NEWFILE (BASEFILE '-' = origin/FullDecomp-C)"""
import os,re,sys,subprocess,difflib
L=os.environ['L'];S=os.environ['S'];k,b,n,h=sys.argv[1:]; f='rebuild/include/'+h
g=subprocess.run(['git','-C',S+'/wt_cb4_t','show','origin/FullDecomp-C:'+f],capture_output=True).stdout.decode('latin-1')
b=g if b=='-' else open(b,encoding='latin-1',newline='').read(); n=open(n,encoding='latin-1',newline='').read()
p=L+'/k/%s.patch'%k; t=open(p,encoding='latin-1',newline='').read(); P=re.split(r'(?m)^(?=diff --git )',t); i=[j for j,x in enumerate(P) if x.startswith('diff --git a/'+f+' ')]
assert len(i)==1,i; old=P[i[0]]; ix=re.search(r'(?m)^index .*\n',old)
bl=subprocess.run(['git','hash-object','--stdin'],input=b.encode('latin-1'),capture_output=True).stdout.decode().strip(); nl=subprocess.run(['git','hash-object','--stdin'],input=n.encode('latin-1'),capture_output=True).stdout.decode().strip()
if ix: print('old',ix[0].strip(),'new',bl[:10],nl[:10])
P[i[0]]='diff --git a/%s b/%s\n'%(f,f)+('index %s..%s 100644\n'%(bl[:10],nl[:10]) if ix else '')+''.join(difflib.unified_diff(b.splitlines(1),n.splitlines(1),'a/'+f,'b/'+f)); open(p,'w',encoding='latin-1',newline='').write(''.join(P)); print(k,h,'written',P[i[0]].count('\n+'),'plus lines')
