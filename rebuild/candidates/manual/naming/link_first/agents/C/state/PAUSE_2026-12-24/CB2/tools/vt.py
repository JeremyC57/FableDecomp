"""vt.py CMPDIR ROW...: vtgate2 on the head and new object of each row; a line per row and every BAD line of the new one"""
import os,sys,subprocess
O=sys.argv[1];W=os.environ['W'];LT=os.environ['LT']
def g(a,w):
    r=subprocess.run(['python3',LT+'/coordinator/vtgate2.py','%s/%s.%s.obj'%(O,a,w)],capture_output=True,text=True,env=dict(os.environ,W=W)); return (r.stdout+r.stderr[-500:]).strip().split('\n')
for a in sys.argv[2:]:
    h,n=g(a,'head'),g(a,'new'); open('%s/%s.vt'%(O,a),'w').write('\n'.join(h)+'\n=====NEW\n'+'\n'.join(n)+'\n')
    print(a,'HEAD:',h[-1][:90],'| NEW:',n[-1][:90],flush=True)
    for l in n:
        if 'BAD' in l and l!=n[-1]: print('    ',l[:260])
