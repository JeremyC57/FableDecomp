# atcmp.py SRC ROW SYMBOL=ADDR...: compile SRC (as ROW) and compare the copy of SYMBOL with Fable.exe at ADDR (a booking for this run only)
import os,sys,subprocess,tempfile
s,r=sys.argv[1:3]; T=os.environ['L']+'/nv/at'; os.makedirs(T,exist_ok=True); o=f'{T}/{r}.obj'
if os.path.exists(o): os.remove(o)
x=subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py',s,o],capture_output=True,text=True)
if not os.path.exists(o): sys.exit('NO OBJECT '+x.stdout[-600:])
nh=f'{T}/{r}.nh.tsv'; t=open('rebuild/oracles/nohome_copies.tsv').read(); A=[a.rsplit('=',1) for a in sys.argv[3:]]
open(nh,'w').write(t+''.join(f'{n}\taddr:{a}\tT\ttrial\n' for n,a in A))
y=subprocess.run(['python3','-I','-B',os.environ['LT']+'/pk_all/pk_all.py',o,r,'--leaf=x','--tsv','--nohome='+nh,'--reach-vtables'],capture_output=True,text=True).stdout.splitlines()
print(r,y[0][:170] if y else '?')
for l in y[1:]:
    c=l.split('\t'); 
    if any(c[-1]==n for n,a in A) or ('\tEQ' not in l and 'NOADDR' not in l and l.strip()): print('   ',l[:230])
