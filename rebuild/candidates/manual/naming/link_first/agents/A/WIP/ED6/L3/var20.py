"""var20.py : the test of the unwind row 0x01215020 against wrong variants of its function 0x00C3DCD0 (the row's object is that function's unit). Appends the results to w/v52.txt."""
import sys,os,subprocess,shutil; sys.path.insert(0,'.')
from base import *
ns={}; exec(open(os.environ['S']+'/keep/ED6/e/vLEFT3.py').read(),ns); out=[]
for v in [v for v in ns['V'] if v[0]=='00c3dcd0']:
    a,n,o,w=v[:4]; h=v[4:]; d='w/var/'; shutil.rmtree(d,ignore_errors=True); shutil.copytree('w/LEFT3/rebuild',d+'rebuild')
    os.rename(d+'rebuild/include',d+'inc'); subprocess.check_call(['cp','-rs',W+'rebuild/include',d+'rebuild/include']); subprocess.check_call(['cp','-r','--remove-destination',d+'inc/.',d+'rebuild/include'])
    p=d+'rebuild/include/'+h[0]; x=open(p,encoding='latin1').read(); assert x.count(o)==1; os.remove(p); open(p,'w',encoding='latin1').write(x.replace(o,w)); open(d+'rows','w').write(a+'\n')
    subprocess.run(['python3','-B','sample.py',d+'rows',d,d+'o'],check=False,capture_output=True); os.makedirs(d+'q'); shutil.copyfile(d+'o/obj/%s.obj'%a,d+'q/01215020.obj'); open(d+'rows','w').write('01215020\n')
    subprocess.run(['python3','-B','testchk.py',d+'rows',d+'q',d+'t.tsv',d[:-1]],check=True,capture_output=True); r=open(d+'t.tsv').read().split('\t')[1]; out.append('01215020\t%s\t%s\n'%(n,r)); print(out[-1],end='')
t=[l for l in open('w/v52.txt') if not l.startswith('01215020')]; open('w/v52.txt','w').write(''.join(t+out)); print(len(t+out),'variants')
