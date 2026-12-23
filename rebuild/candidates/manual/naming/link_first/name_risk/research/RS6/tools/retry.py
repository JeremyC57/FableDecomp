"""retry.py REGEX: rows whose failure text (or 'CTOR') matches are edited again with the present recipes; kept when more names go -> work/res.jsonl, work/new; the proof of the row is dropped"""
import runall as RA; from edit import *
if __name__=='__main__':
    T={}
    for u,L in RA.U.items(): T[u]=dict(L)
    rx=re.compile(sys.argv[1]); res=[json.loads(l) for l in open(ME+'/work/res.jsonl')]; todo=[]
    for r in res:
        u=r['u']
        for x,w in r['bad'].items():
            g=r['self'] if r['self'] and x==RA.slf.get(u) else T.get(u,{}).get(x,'')
            if rx.search(w) or ('CTOR' in sys.argv[1] and x.startswith('??0') and g.startswith('??0')): todo.append(r); break
    print(len(todo),flush=True); c=collections.Counter(); ch={}; t0=time.time() if 'time' in globals() else 0
    out=open(ME+'/work/retry_out.jsonl','a')
    for i,r in enumerate(todo):
        u=r['u']
        try: nt,ok,bad=row(u,W+'/rebuild/src/compiled/'+RA.ent[u]['Source'],RA.rows[u][3],RA.U.get(u,[]),RA.slf.get(u,''),selfnew=RA.NEW.get(u))
        except Exception as z: c['error']+=1; continue
        if len(ok)>len(r['ok']):
            open(ME+'/work/new/%s.cpp'%u,'w',encoding='utf-8',errors='surrogateescape',newline='').write(nt); ch[u]=dict(u=u,ok=ok,bad=bad,n=r['n'],self=RA.NEW.get(u)); out.write(json.dumps(ch[u])+'\n'); out.flush(); c['better']+=len(ok)-len(r['ok'])
        else: c['same']+=1
        if i%100==0: print(i,dict(c),flush=True)
    cur=[json.loads(l) for l in open(ME+'/work/res.jsonl')]; open(ME+'/work/res.jsonl','w').writelines(json.dumps(ch.get(r['u'],r))+'\n' for r in cur)
    json.dump(sorted(ch),open(ME+'/work/reprove.json','w')); print(dict(c),len(ch))
