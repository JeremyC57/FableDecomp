"""runall.py [--c]: (--c = only the pairs whose landed row lies in the ranges of account C; default = all others) every object that uses a wrong name: the edit engine -> work/new/<row>.cpp and work/res.jsonl (resumes)"""
import time; from edit import *; from side import rows_b
db=json.load(open(ME+'/work/db.json')); sd=json.load(open(ME+'/work/side.json')); ent=catalog(); rows={r[0]:r for r in tsv(LK+'/lp4/rows.tsv')}
slf=dict((r[0],r[1]) for r in tsv(LK+'/lp4/self.tsv',False)); br,_=rows_b()
U=collections.defaultdict(list); NEW={}
tab=lambda o:bool(o['refs']) and all(s.startswith('??_7') for v in o['refs'].values() for s in v)
CC='--c' in sys.argv; SFX='_c' if CC else ''
for o,x in zip(db,sd):
    if in_c(o['a'])!=CC: continue
    if x['side']=='row' and o['a'] not in br: NEW[o['a']]=x['target']; U[o['a']]
    if x['side']=='use' and not tab(o):
        for u in o['need']:
            if u not in br: U[u].append((o['x'],x['target']))
os.makedirs(ME+'/work/new'+SFX,exist_ok=True); R=ME+'/work/res%s.jsonl'%SFX
done={json.loads(l)['u'] for l in open(R)} if os.path.exists(R) else set()
todo=[u for u in sorted(U) if u in ent and u not in done]
if __name__=='__main__':
    print(len(U),len(todo),flush=True); t0=time.time(); out=open(R,'a')
    for i,u in enumerate(todo):
        try: nt,ok,bad=row(u,W+'/rebuild/src/compiled/'+ent[u]['Source'],rows[u][3],U[u],slf.get(u,''),selfnew=NEW.get(u))
        except Exception as z: nt,ok,bad=None,{},{x:'engine error '+repr(z)[:100] for x,_ in U[u]} or {'self':repr(z)[:100]}
        if nt: open(ME+'/work/new%s/%s.cpp'%(SFX,u),'w',encoding='utf-8',errors='surrogateescape',newline='').write(nt)
        out.write(json.dumps(dict(u=u,ok=ok,bad=bad,n=len(U[u]),self=NEW.get(u)))+'\n'); out.flush()
        if i%500==0: print(i,int(time.time()-t0),flush=True)
