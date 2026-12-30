"""inctest.py HDRDIR INCROWS OUT: rows whose test reaches a changed header (through headers or through sources it includes) and that INCROWS lacks"""
import os,re,glob,sys
W='SCRATCH/lanes/CD2/tree/rebuild/'; inc=lambda p:{os.path.basename(x) for x in re.findall(r'#\s*include\s+["<]([^">]+)',open(p,errors='replace').read())}
R=set(os.listdir(sys.argv[1])); G={}
for r,d,fs in os.walk(W+'include'):
    for f in fs: G.setdefault(f,set()).update(inc(os.path.join(r,f)))
n=0
while n!=len(R): n=len(R); R|={h for h,i in G.items() if i&R}
X={}
for t in ('src','tests'):
    for r,d,fs in os.walk(W+t):
        for f in fs:
            if f.endswith('.cpp'): X[(t,f)]=inc(os.path.join(r,f))
hit={k for k,i in X.items() if i&R}; n=0
while n!=len(hit): n=len(hit); hn={k[1] for k in hit}; hit|={k for k,i in X.items() if i&hn}
have=set(open(sys.argv[2]).read().split()); row=lambda f:(re.search(r'_([0-9a-f]{8})(?:_test)?\.cpp$',f) or [0,None])[1]
new=sorted({row(k[1]) for k in hit if row(k[1])}-have); open(sys.argv[3],'w').write('\n'.join(new)+'\n'); print(len(hit),'files',len(new),'rows more',new[:12])
