"""ppclean.py [fix] [CACHE]: records of pp_cache whose files stand under a full path outside the stub folder. orphan_check.py writes them when its tree is a folder of links (cpp resolves
system folders to the real path); ppcache.py then checks that other tree and takes the record for any tree. fix: take them out, originals kept in CACHE_bad. (30 Dec, C_CPPFORM_1)"""
import os,json,sys,collections,time,shutil
S=os.environ['S'];fix='fix' in sys.argv; D=S+'/'+([a for a in sys.argv[1:] if a!='fix'] or ['pp_cache'])[0]; T=S+'/stubinc_equiv/'
bad=collections.Counter();n=f=0;hh=collections.Counter();ex=[];idn=collections.Counter()
B=D+'_bad'
if fix: os.makedirs(B,exist_ok=True)
for e in os.scandir(D):
    if not e.name.endswith('.json'): continue
    raw=open(e.path).read()
    if raw.count(S+'/wt')==0 and '"/' not in raw.replace('"'+T,''): continue
    try: L=json.loads(raw)
    except ValueError: continue
    k=[r for r in L if any(p.startswith('/') and not p.startswith(T) for p,_ in r['deps'])]
    if not k: continue
    f+=1;n+=len(k);hh[time.strftime('%d %H:%M',time.gmtime(e.stat().st_mtime))[:-1]]+=1
    for r in k:
        p=[p for p,_ in r['deps'] if p.startswith('/') and not p.startswith(T)][0]
        bad[p.split('/rebuild/')[0]]+=1; idn[r['names'][:10]]+=1
        if len(ex)<3: ex.append((e.name,r['ident'],[p for p,_ in r['deps'] if not p.startswith(T)][:3],r['names'][:10]))
    if fix:
        shutil.copy2(e.path,B+'/'+e.name); g=[r for r in L if r not in k]
        if g:
            q=e.path+'.tmpfix'; open(q,'w').write(json.dumps(g)); os.replace(q,e.path)
        else: os.remove(e.path)
print('files',f,'records',n); print(bad.most_common(8)); print(idn.most_common(6)); print(sorted(hh.items())); [print(x) for x in ex]
