"""flags.py: `// Flags:` lines hold flags only; what stood behind them goes to a line of its own"""
import re,glob,os
I='SCRATCH/lanes/CB3/in/C_NCURE_6/'
CE={q[0]:q[3] for q in (l.rstrip('\n').split('\t') for l in open(I+'CATALOG_EDITS.tsv')) if q[1]=='CompilerFlags'}
for p in sorted(glob.glob(I+'src/*.cpp')):
    r=os.path.basename(p)[:-4];t=open(p).read();o=t
    t=re.sub(r'^// Flags: none\n','',t,flags=re.M)
    t=re.sub(r'^// CompilerFlags: /Gr\n','// Flags: /Gr\n',t,flags=re.M).replace('`// CompilerFlags: /Gr`','`// Flags: /Gr`')
    m=re.search(r'^// Flags: *(.*)$',t,re.M)
    if m:
        fl=' '.join(re.match(r'((?:/\S+ *)+)',m[1])[1].split());rest=m[1][len(re.match(r'((?:/\S+ *)+)',m[1])[1]):].strip()
        rest=rest.strip('- ').strip()
        if rest.startswith('(') and rest.endswith(')'):rest=rest[1:-1]
        new='// Flags: '+fl
        if rest:new+='\n// '+rest[0].upper()*(not rest.startswith('/'))+rest[(0 if rest.startswith('/') else 1):] 
        t=t[:m.start()]+new+t[m.end():]
        if r in CE or fl!=m[1]:print(r,'|',fl,'|',CE.get(r),'|',rest[:90])
    if t!=o:open(p,'w').write(t if t.endswith('\n') else t+'\n')
for r in CE:
    t=open(I+'src/%s.cpp'%r).read();m=re.search(r'^// Flags: *(.*)$',t,re.M)
    if not m:print('NO FLAGS LINE',r,CE[r])
