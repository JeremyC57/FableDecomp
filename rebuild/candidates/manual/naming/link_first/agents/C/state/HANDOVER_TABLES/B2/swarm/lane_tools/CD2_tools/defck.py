# defck.py definers.tsv KIT...: every outside definer (row not in the kit) of a kit's new own names, compiled at HEAD and compared with Fable.exe at the home address
import os,sys,subprocess
from concurrent.futures import ThreadPoolExecutor
L=os.environ['L'];LT=os.environ['LT'];os.chdir(os.environ['W']);sys.path[:0]=[LT+'/naming_batch'];import census_pairs as CP
ent=CP.catalog('.');O=L+'/nv/ovlo/h';J=[]
for l in open(sys.argv[1]):
    k,a,n,d=l.rstrip('\n').split('\t')
    if k not in sys.argv[2:]: continue
    f=f'{L}/in/{k}/rows.txt'; R=set(open(f).read().split()) if os.path.exists(f) else set()
    x=[r for r in d.split() if r not in R and r in ent]
    if len(x)>25: print('NOTE',a,len(x),'definers, 25 read')
    J+=[(k,a,n,r) for r in x[:25]]
def cc(r):
    o=f'{O}/{r}.obj'
    if not os.path.exists(o): subprocess.run(['nice','-n','10','timeout','90','python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[r]['Source'],o]+[f for f in (ent[r].get('CompilerFlags') or '').split() if f not in('none','(none)','/O2','/Oy','/W3')],capture_output=True,env={**os.environ,'FABLE_ROOT':os.environ['W']})
    return o
with ThreadPoolExecutor(1) as e: list(e.map(cc,sorted({j[3] for j in J})))
for k,a,n,r in J:
    o=f'{O}/{r}.obj'
    if not os.path.exists(o): print(k,a,r,'NOCOMPILE'); continue
    p=subprocess.run(['python3',L+'/tools/thinck.py',o,a,n],capture_output=True,text=True).stdout.split('\n'); print(k,a,'in',r,p[0][:110]); 
    if ' EQ ' not in p[0]: print('\n'.join('     '+x[:170] for x in p[1:7] if x))
