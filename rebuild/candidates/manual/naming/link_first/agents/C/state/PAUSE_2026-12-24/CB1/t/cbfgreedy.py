# greedy: adds one declaration line after another to 0x00CBFB7D, keeps it when the row stays equal
import os,subprocess,sys,glob,time
L=os.environ['L']; F=glob.glob('rebuild/src/compiled/*/*/*_00cbfb7d.cpp')[0]; X=sys.argv[1]
import re
ls=open(X).read().split('\n'); n0=int(sys.argv[2]) if len(sys.argv)>2 else 2; head=ls[:2]; ds=[l for l in ls[n0:] if l.strip()]; keep=[l for l in ls[2:n0] if l.strip()]
def t(d):
    open(L+'/v12/cbf.try','w').write('\n'.join(head+d)+'\n'); subprocess.run(['python3',L+'/t/cbf.py',L+'/v12/cbf.try',F],check=True)
    e=subprocess.run(['python3',L+'/t/eqall2.py','00cbfb7d'],capture_output=True,text=True).stdout
    n=subprocess.run(['python3',L+'/t/neqx.py',L+'/v12/cx','00cbfb7d'],capture_output=True,text=True).stdout
    return 'equal 1 of 1' in e, n.count('USED'), n.count('unused'), ('C1001' in e and 'ICE' or 'COMPILE' in e and 'ERR' or e[:150].replace('\n',' '))
for l in ds:
    r=t(keep+[l]); 
    if r[0]: keep.append(l); open(L+'/v12/cbf.keep2','w').write('\n'.join(head+keep)+'\n')
    print(time.strftime('%T'),r,l[:110],flush=True)
open(L+'/v12/cbf.keep','w').write('\n'.join(head+keep)+'\n'); print('END',t(keep))
