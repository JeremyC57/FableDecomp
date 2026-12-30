"""msvcpre.py KIT INPUT : msvcguard.py's rule on a PREPARED kit (INPUT/src, INPUT/hdr), HEAD of the checkout"""
import sys,os,re,glob,subprocess,collections
T='SCRATCH/swarm/tool/'; t=open(T+'msvcguard.py').read(); ns={'re':re,'collections':collections}; exec(t[t.index('P=re.compile'):t.index('n=f=0')],ns); bare=ns['bare']; W='/home/user/FableDecomp/'
k,I=sys.argv[1:3]; F={}
for l in subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled','rebuild/include'],capture_output=True,text=True).stdout.split('\n'):
    m=re.search(r'([0-9a-f]{8})\.cpp$',l); F[m.group(1) if m else os.path.basename(l)]=l
n=0
for p in sorted(glob.glob(I+'/src/*.cpp')+glob.glob(I+'/hdr/**/*.h',recursive=True)):
    b=os.path.basename(p); h=F.get(b[:8] if b.endswith('.cpp') else b); d=bare(open(p,errors='replace').read())-(bare(open(W+h,errors='replace').read()) if h else collections.Counter())
    if d: n+=1; print('UNGUARDED',b,dict(d))
print('MSVCPRE',k,'files with new unguarded pragmas',n)
