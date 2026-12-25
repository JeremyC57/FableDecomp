import os,re,subprocess,sys,glob
L=os.environ['L'];S=os.environ['S'];W=os.environ['W'];D=L+'/v12/pk4/';H=glob.glob(L+'/v12/kt/head_*')[0]
want=sys.argv[1:]; tree=open(L+'/pm/r1tree.txt').read().split()
sys.path.insert(0,L+'/v12/pk')
P={}
for p in sorted(glob.glob(S+'/r2/R1/patches/R1_*.patch')):
    t=open(p,encoding='latin-1',newline='').read()
    for x in re.split(r'(?m)^(?=diff --git )',t):
        if x.startswith('diff'):
            f=re.search(r' b/(\S+)',x.split('\n')[0])[1]; P[f]=(x,p)
os.makedirs(D+'tree2',exist_ok=True)
for a in want:
    fs=[f for f in P if re.search(r'_%s(_test)?\.cpp$'%a,f)]
    if not [f for f in fs if '/src/' in f]: print(a,'NO R1 SOURCE'); continue
    for f in fs:
        dst=D+'tree2/'+f; os.makedirs(os.path.dirname(dst),exist_ok=True)
        if os.path.exists(H+'/'+f): open(dst,'wb').write(open(H+'/'+f,'rb').read())
        elif os.path.exists(dst): os.remove(dst)
        r=subprocess.run(['patch','-p1','-s','--no-backup-if-mismatch','-d',D+'tree2'],input=P[f][0].encode('latin-1'),capture_output=True)
        if r.returncode and '/tests/' in f:
            open(dst,'wb').write(subprocess.run(['git','-C',W,'show','HEAD:'+f],capture_output=True).stdout) 
            r=subprocess.run(['patch','-p1','-s','--no-backup-if-mismatch','-d',D+'tree2'],input=P[f][0].encode('latin-1'),capture_output=True)
        if r.returncode: print(a,'FAILS',f,r.stdout[:200])
        elif '/src/' in f: open(D+'src/%s.cpp'%a,'wb').write(open(dst,'rb').read()); inc=re.findall(r'#include "([^"]+)"',open(dst,encoding='latin-1').read()); print(a,'ok',*inc)
        else: open(D+'test/%s.cpp'%a,'wb').write(open(dst,'rb').read()); print(a,'test')
