import sys,os,re,subprocess
from pathlib import Path
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline'); import verify_and_land as V
sys.path.insert(0,os.environ['W']+'/'+os.environ['LT']+'/coordinator/kit'); 
e=V.env(); syms=open(sys.argv[1]).read().split('\n'); syms=[s for s in syms if s]
out=Path(os.environ['FABLE_P5_WORK'])/'scan'
mykit=sys.argv[2]
import importlib.util
spec=importlib.util.spec_from_file_location('cc',os.environ['W']+'/'+os.environ['LT']+'/coordinator/kit/comdat_cmp.py')
for src in sys.argv[3:]:
    p=Path(src); t=p.read_text(encoding='utf-8',errors='replace')
    m=re.search(r'^// Flags:(.*)$',t,re.M); fl=[f for f in (m.group(1).split() if m else []) if f.startswith('/')]
    a=re.search(r'_([0-9a-f]{8})\.cpp$',p.name).group(1)
    (out/(a+'.cpp')).write_text(V.vc71(t),encoding='utf-8')
    V.cl(["/nologo","/c"]+V.BASE_FLAGS+fl+[f"/Fo{out/(a+'.obj')}",str(out/(a+'.cpp'))],e)
    if not (out/(a+'.obj')).exists(): print(a,'NOOBJ'); continue
    for s in syms:
        r=subprocess.run(['python3',os.environ['W']+'/'+os.environ['LT']+'/coordinator/kit/comdat_cmp.py',s,mykit,str(out/(a+'.obj'))],capture_output=True,text=True)
        last=(r.stdout.strip().split('\n') or [''])[-1]
        print(a, s[:40], 'IDENT' if r.returncode==0 else ('absent' if 'hit' in r.stderr else last))
