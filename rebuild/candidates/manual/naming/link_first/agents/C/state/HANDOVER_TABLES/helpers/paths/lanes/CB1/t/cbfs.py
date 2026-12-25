# cbfs.py KEEP PATTERN HOME LEN BODY: small object of 0x00CBFB7D's prelude (KEEP) + BODY, to try one specialization quickly; prints both disassemblies side by side
import sys,os,glob,subprocess
from lib import *
F=glob.glob('rebuild/src/compiled/*/*/*_00cbfb7d.cpp')[0]; subprocess.run(['python3',L+'/t/cbf.py',sys.argv[1],L+'/v12/cbfs.full'],check=True)
t=open(L+'/v12/cbfs.full',newline='',encoding='latin1').read(); i=t.index('CDefinitionManager* GFGetPDefinitionManager();'); p=os.path.dirname(F)+'/zz_cbfs_00cbfb7d.cpp'
open(p,'w',newline='',encoding='latin1').write(t[:i]+open(sys.argv[5]).read()); o=L+'/v12/cbfs.obj'
r=cc(p,o,flags('00cbfb7d')); os.remove(p)
if r[0]: print(r[1][:1500]); sys.exit()
q=subprocess.run([os.environ['S']+'/research/venv/bin/python',L+'/t/disc.py',o,*sys.argv[2:5]],capture_output=True,text=True); a,b=(q.stdout.split('--home')+[''])[:2]; a=a.split('\n'); b=b.strip('\n').split('\n')
print(q.stderr[-300:])
for k in range(max(len(a)-1,len(b))): print('%-62s | %s'%((a[k+1] if k+1<len(a) else '')[:62],b[k][:60] if k<len(b) else ''))
