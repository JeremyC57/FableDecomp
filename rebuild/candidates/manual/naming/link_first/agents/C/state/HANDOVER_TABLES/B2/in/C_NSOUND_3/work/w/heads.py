import re,glob,os,sys
L='SCRATCH/lanes/CD2/'; N=L+sys.argv[1]+'/'
hd=' '.join(open(f,errors='replace').read() for g in('libpk','engine') for f in glob.glob(N+'t/rebuild/include/%s/*.h'%g)) 
df=set(re.findall(r'\b(?:class|struct|union|namespace)\s+(\w+)',hd))
for f in sorted(glob.glob(N+'src/*.cpp')):
    t=open(f,errors='replace').read(); c='\n'.join(l for l in t.split('\n') if l.startswith('//')); code=re.sub(r'//[^\n]*','',t); loc=set(re.findall(r'\b(?:class|struct)\s+(\w+)',code)); b=os.path.basename(f)[:8]; o=set()
    for k,m in re.findall(r'\b([A-Z]\w+)::(~?\w+)',c):
        if k not in df|loc: o.add(k+'::'+m)
    for l in c.split('\n'):
        if re.search(r'local (model|struct|copy)|sweep1|NAME_FIXES|by address|stand-in|noinline|auto_inline|SReadRequest|[a-z]_00c[0-9a-f]{5}\b|agent\d|chunk \d',l) : o.add('>> '+l[:230])
    # members named in comments (`m_x`) that the code or headers do not have
    for m in set(re.findall(r'\bm_\w+',c)):
        if m not in code and m not in hd: o.add('MEMBER '+m)
    if o: print(b,*sorted(o),sep='\n   ')
