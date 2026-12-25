"""loc.py: classes that a draft defines itself although a shared header defines them (engine/<Class>.h or any other)"""
import re,os,glob,collections,sys
L=os.environ['L']+'/'; PAT=re.compile(r"(?:^|[^A-Za-z0-9_<,])(?:struct|class) +([A-Za-z_][A-Za-z0-9_]*)\s*(?::[^:{;][^{;]*)?\{",re.M); I=L+'ht/rebuild/include/'
m=lambda t:set(PAT.findall(re.sub(r'//.*','',t))); ix=collections.defaultdict(list)
for h in glob.glob(I+'**/*.h',recursive=True):
    for c in m(open(h,errors='replace').read()): ix[c].append(h[len(I):])
for f in sorted(glob.glob(L+'d6/src/*.cpp')):
    c=[(x,[h for h in ix[x]][:2]) for x in sorted(m(open(f).read())) if ix[x]]
    own=[(x,h) for x,h in c if any(y.endswith('/'+x+'.h') or y.endswith('_'+x+'.h') for y in h)]
    if c: print(os.path.basename(f)[:8],'OWNHDR',[x for x,_ in own],'other',[(x,h[0]) for x,h in c if (x,h) not in own][:6])
