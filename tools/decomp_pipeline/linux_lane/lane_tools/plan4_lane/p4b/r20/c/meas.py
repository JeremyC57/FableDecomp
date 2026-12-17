# meas.py : compile each includer of 0x006F5C10 (and itself) with HEAD text (head/) and with the DECREMENT_SIZE_BODY define (new/)
import os, sys, subprocess, re
from concurrent.futures import ThreadPoolExecutor
S=os.environ['S']; D=S+'/p4b/r20/c'; ROOT=S+'/wt_p4b20'; os.chdir(ROOT); LT=ROOT+'/tools/decomp_pipeline/linux_lane/lane_tools'
sys.path.insert(0, LT+'/naming_batch'); import census_pairs as CP
cat=CP.catalog(ROOT); bysrc={kv['Source']:a for a,kv in cat.items() if kv.get('Source')}
OWN='rebuild/src/compiled/00/6f/CCreatureActionBase_StatRegisterClass_006f5c10.cpp'
inc=subprocess.run(['grep','-rl','CCreatureActionBase_StatRegisterClass_006f5c10','rebuild/src'],capture_output=True,text=True).stdout.split()
rows=sorted(bysrc[p[len('rebuild/src/compiled/'):]] for p in inc if p.startswith('rebuild/src/compiled/') and not p.endswith('_test.cpp') and p[len('rebuild/src/compiled/'):] in bysrc)
open(D+'/rows.txt','w').write('\n'.join(rows)+'\n'); print(len(rows), 'rows;', len(inc), 'files', flush=True)
def cc(a,o):
    kv=cat[a]; sp='rebuild/src/compiled/'+kv['Source']
    fl=[f for f in kv.get('CompilerFlags','').split() if f not in ('/O2','/Oy','/W3','none')]
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['python3','-I',LT+'/c32x/fx/cc.py',sp,o]+fl,capture_output=True,text=True)
    if r.returncode or not os.path.exists(o): open(o+'.log','w').write(r.stdout+r.stderr)
    return os.path.exists(o)
head=open(OWN).read()
for d in ('head','new'): os.makedirs(D+'/'+d,exist_ok=True)
with ThreadPoolExecutor(3) as ex: res=list(ex.map(lambda a: cc(a,D+'/head/%s.obj'%a), rows))
print('head', sum(res), flush=True)
new=head.replace('#define FABLE_RETAIL_STLP_MAP\n','#define FABLE_RETAIL_STLP_MAP\n#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY\n',1); assert new!=head
open(OWN,'w').write(new)
try:
    with ThreadPoolExecutor(3) as ex: res=list(ex.map(lambda a: cc(a,D+'/new/%s.obj'%a), rows))
finally: open(OWN,'w').write(head)
print('new', sum(res), flush=True)
