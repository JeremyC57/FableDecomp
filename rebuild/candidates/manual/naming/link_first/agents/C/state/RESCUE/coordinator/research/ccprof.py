import sys,time,re,os
sys.dont_write_bytecode=True
W=os.environ['FABLE_ROOT']; sys.path.insert(0,W+'/tools/decomp_pipeline')
t=time.process_time(); import verify_and_land as V; a=time.process_time()
ps=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig',errors='replace').read(); b=time.process_time()
n=0
for m in re.finditer(r"\bCompiler *= *'([^']*)'",ps):
    x=ps.rfind("[pscustomobject]@{",0,m.start()); e=ps.find("\n    }",m.start()); n+=1; re.search(r"\bSource *= *'nix'",ps[x:e])
c=time.process_time(); print(f'cpu: import {a-t:.2f}s, read catalog {b-a:.2f}s, search {c-b:.2f}s ({n} hits)')
