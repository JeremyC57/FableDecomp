"""tb.py ADDR... : (texts in the worktree) compile the row as catalogued and run its behaviour test as verify_and_land.behaviour_of does: self-contained first, then with the row's object"""
import os,sys,glob,re,subprocess
from pathlib import Path
W=os.environ['W']; sys.path.insert(0,W+'/tools/decomp_pipeline'); a_=sys.argv[1:]; sys.argv=['x']; import verify_and_land as V
ps=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); w=Path(os.environ['L']+'/tb'); w.mkdir(exist_ok=True)
e=dict(os.environ)
try: e=V.toolset_env(V.env()) if hasattr(V,'env') else V.toolset_env(e)
except Exception as x: print('env',x)
for a in a_:
    b=ps[ps.index("Address = '%s'"%a):][:1500]; q=dict(re.findall(r"(\w+) = '([^']*)'",b[:b.index('}')])); o=os.environ['L']+'/try/%s.obj'%a
    subprocess.run(['bash',os.environ['KEEP']+'/try.sh',a],capture_output=True)
    print(a,V.behaviour_of(open(W+'/rebuild/tests/'+q['TestSource']).read(),a,q['PassPattern'],w,e,o),flush=True)
