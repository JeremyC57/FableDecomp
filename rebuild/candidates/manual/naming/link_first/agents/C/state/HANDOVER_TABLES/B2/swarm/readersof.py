"""readersof.py TREE HEADER.. : landed rows whose source reaches one of the headers (path under rebuild/include), any #include whether active or not"""
import sys,re,glob,os
T=sys.argv[1].rstrip('/')+'/rebuild/'; I=T+'include/'; want=set(sys.argv[2:]); g={}
inc=lambda p:re.findall(r'(?m)^\s*#\s*include\s*"([^"]+)"',open(p,encoding='latin1').read())
for r,_,f in os.walk(I):
    for x in f: p=os.path.join(r,x); g[os.path.relpath(p,I)]=inc(p)
def res(b,x): return next((c for c in(os.path.normpath(os.path.join(os.path.dirname(b),x)),os.path.normpath(x)) if c in g),None)
hit=set(want); ch=1
while ch:
    ch=0
    for h,L in g.items():
        if h not in hit and any(res(h,x) in hit for x in L): hit.add(h); ch=1
S={os.path.basename(p):p for p in glob.glob(T+'src/compiled/*/*/*.cpp')}; d={b:inc(p) for b,p in S.items()}; bad=set(); ch=1
while ch:
    ch=0
    for b,L in d.items():
        if b not in bad and any(os.path.normpath(x) in hit or os.path.basename(x) in bad for x in L): bad.add(b); ch=1
print('\n'.join(sorted(b[-12:-4] for b in bad)))
