"""difflist.py KDIR : for every DIFFERENT pair of KDIR/DEFINERS.tsv: size of the copy and of the home, who refers to the copy in the definer's object (compiled at HEAD), and which of the two comes first in catalog order"""
import sys,os,re,subprocess
K='/opt/fable_lane/p9_b6/'; kd=sys.argv[1]; W=K+'wt3'; sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit')
from objeq_rename import coff
A=re.findall(r"\bAddress = '([0-9a-f]{8})'",open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read()); ix={a:i for i,a in enumerate(A)}
def info(o,s):
    secs,syms=coff(o); d=[x for x in syms.values() if x['name']==s and x['sec']>0]
    if not d: return 'none (only declared at HEAD, the index is older)',[]
    n=d[0]['sec']; R=set()
    names={}
    for x in syms.values():
        if x['sec']>0 and x['cls'] in(2,3) and not x['name'].startswith(('$','.')): names.setdefault(x['sec'],x['name'])
    for i,c in enumerate(secs,1):
        if i==n or c['name'].startswith('.debug'): continue
        for r in c['rel']:
            if syms[r[1]]['name']==s: R.add(names.get(i,c['name']))
    sz=secs[n-1].get('size') or len(secs[n-1].get('data',b'')); return sz,sorted(R)
for l in open(kd+'/DEFINERS.tsv').read().rstrip('\n').split('\n')[1:]:
    h,r,k,x,s=l.split('\t')
    if x=='IDENTICAL': continue
    p=subprocess.run(['git','-C',W,'ls-files',f'rebuild/src/compiled/*_{r}.cpp'],capture_output=True,text=True).stdout.strip()
    subprocess.run(['bash',K+'w2/v/g3.sh',W+'/'+p,r],capture_output=True); sz,R=info(f'{K}try/g3_{r}/{r}.obj',s)
    f=sorted(k_ for k_ in [kd+'/thin/'+h+'.cpp'] if os.path.exists(k_)); subprocess.run(['bash',K+'w2/v/g3.sh',f[0],h],capture_output=True); hz,_=info(f'{K}try/g3_{h}/{h}.obj',s)
    print(f'{h}\t{r}\tcopy {sz} home {hz}\t{"HOME first" if ix[h]<ix[r] else "DEFINER first"} ({ix[h]} / {ix[r]})\treferenced by: {"; ".join(R)[:200] or "nothing"}')
