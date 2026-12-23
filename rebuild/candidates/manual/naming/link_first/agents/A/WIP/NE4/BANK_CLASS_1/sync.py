import os,sys,shutil
a,b=sys.argv[1:3]
for d in ('rebuild/include','rebuild/src','rebuild/tests','rebuild/build_candidates.ps1'):
    if os.path.isfile(a+'/'+d): continue
    A={os.path.relpath(os.path.join(r,f),a) for r,_,fs in os.walk(a+'/'+d) for f in fs}; B={os.path.relpath(os.path.join(r,f),b) for r,_,fs in os.walk(b+'/'+d) for f in fs}
    for f in B-A: os.remove(b+'/'+f)
    for f in A:
        p,q=a+'/'+f,b+'/'+f
        if not os.path.exists(q) or os.path.getsize(p)!=os.path.getsize(q) or os.path.getmtime(p)!=os.path.getmtime(q): shutil.copy2(p,q)
