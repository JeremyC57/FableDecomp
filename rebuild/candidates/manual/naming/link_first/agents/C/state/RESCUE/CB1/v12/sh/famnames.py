# every landed row whose code or self symbol names a CTCShotDefinition class outside NThingShot, or a stand-in; not in the draft
import re,glob,os,sys
L=os.environ['L']; H=glob.glob(L+'/v12/kt/head_*')[0]+'/rebuild/src/compiled/'
own={os.path.basename(x)[:8] for x in glob.glob(L+'/v12/sh/src/*.cpp')}
for p in sorted(glob.glob(H+'*/*/*.cpp')):
    a=p[-12:-4]
    if a in own: continue
    s=open(p,errors='replace').read()
    if 'CTCShotDefinition' not in s: continue
    code='\n'.join(l for l in s.split('\n') if not l.lstrip().startswith('//'))
    m=sorted(set(re.findall(r'(?:struct|class)\s+CTCShotDefinition\w*\s*(?:\{|;|:)|\w*CTCShotDefinition\w*(?=\s*\()',code)))
    ns='NThingShot' in code
    if m: print(a,'ns' if ns else 'NO-NS',m[:4],os.path.basename(p)[:60])
