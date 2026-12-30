"""inlpre.py KIT INPUT README: inlctl.py's rule on a PREPARED kit (sources of INPUT/src and headers of INPUT/hdr or swarm/hdr diffs), HEAD of the checkout"""
import sys,os,re,subprocess,glob
W='/home/user/FableDecomp'; k,I,R=sys.argv[1:4]
src=open('SCRATCH/swarm/tool/inlctl.py').read(); PAT=eval(re.search(r'^PAT=(\[.*\])$',src,re.M).group(1))
code=lambda t: re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S)
top=re.split(r'^## 1',open(R,errors='replace').read(),flags=re.M)[0].lower(); paras=[p for p in top.split('\n') if p.strip()]
F=globals().setdefault('F',{}); 
for l in subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n'):
    m=re.search(r'([0-9a-f]{8})\.cpp$',l)
    if m: F[m.group(1)]=l
show=lambda p: code(subprocess.run(['git','-C',W,'show','HEAD:'+p],capture_output=True).stdout.decode(errors='replace')) if p else ''
n=bad=0
def rep(key,new,old):
    global n,bad
    for name,pat in PAT:
        x,y=len(re.findall(pat,new)),len(re.findall(pat,old))
        if x>y:
            n+=1; ok=any(key in t and name in t for t in paras); bad+=not ok
            if not ok: print('NOT NAMED',key,name,y,'->',x)
for p in sorted(glob.glob(I+'/src/*.cpp')):
    a=os.path.basename(p)[:8]; rep(a,code(open(p,errors='replace').read()),show(F.get(a)))
for p in sorted(glob.glob('SCRATCH/swarm/hdr/'+k+'/*.diff')):
    t=open(p,errors='replace').read(); plus='\n'.join(l[1:] for l in t.split('\n') if l.startswith('+') and not l.startswith('+++')); minus='\n'.join(l[1:] for l in t.split('\n') if l.startswith('-') and not l.startswith('---'))
    rep(re.sub(r'(\.h)?\.diff$','',os.path.basename(p)).lower(),code(plus),code(minus))
print('INLPRE %s: %d new inline controls, %d not named on top'%(k,n,bad))
