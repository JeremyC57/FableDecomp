import json,sys,os
sys.path.insert(0,os.environ['L']); sys.argv=['x']
from tiers import *
F=json.load(open(L+'/fam.json')); par=F['par']; fam={x['t']:x for x in F['T']}
O={l.split('\t')[0] for l in open(L+'/trk/OPEN.tsv')}
# pair each final table with its mid table: the mid destructor that the final's ctor/dtor funclets jump to
C2={}
for x in F['T']:
    if x['tier']=='mid':
        for a,k in callers(x['dt']): C2.setdefault(a,[]).append(x['t'])
rows=[]; un=[]
for x in F['T']:
    if x['tier']!='final': continue
    fs=[f for r in (x.get('ctor'),x['dt']) if r for f in par.get(r,[])]
    m={t for f in fs for t in C2.get(f,[])}
    if len(m)!=1: un.append((x['t'],m,fs,x.get('ctor')))
    x['mid']=sorted(m)[0] if m else None
    for role,a in [('ctor',x.get('ctor')),('dtor',x['dt']),('deleting dtor',x['g'])]+[('funclet of ctor',f) for f in par.get(x.get('ctor'),[])]+[('funclet of dtor',f) for f in par.get(x['dt'],[])]:
        if a: rows.append((a,x['t'],role))
    if x['mid']:
        y=fam[x['mid']]; rows+= [(y['dt'],x['t'],'middle dtor (table %s)'%y['t']),(y['g'],x['t'],'middle deleting dtor (table %s)'%y['t'])]
for a in ('00c18a80','00c18ad0','00c18b20'): rows.append((a,'-','red-black tree rotation (sheet PKCTR_ROTATE)'))
print('finals without one middle:',un)
json.dump(F['T'],open(L+'/fam2.json','w'))
with open(L+'/GEN_CTR_1_ROWS.tsv','w') as f:
    f.write('address\tfamily\trole\tself_now\ttracker_open\tclaimed\n')
    for a,t,r in rows: f.write('\t'.join([a,t,r,SELF.get(a,''),'y' if a in O else 'n','y' if a in claims else 'n'])+'\n')
from collections import Counter
print(len(rows),len({r[0] for r in rows}),Counter(r[2].split(' (')[0] for r in rows)); print('not open',sum(1 for r in rows if r[0] not in O))
mids={x['mid'] for x in F['T'] if x['tier']=='final'}; print('mids unused',[x['t'] for x in F['T'] if x['tier']=='mid' and x['t'] not in mids])
