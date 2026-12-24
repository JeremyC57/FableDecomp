# hdrlines.py KIT...: for each header of in/KIT/hdr: FABLE_STATIC_ASSERT / __LINE__ lines whose line number changes against HEAD, and how many landed sources include it (directly or through headers)
import sys,os,re,subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4'
inc={}
for l in subprocess.run(['grep','-rnoE','--include=*.h','--include=*.cpp','#include "[^"]+"','rebuild/include','rebuild/src/compiled'],capture_output=True,text=True).stdout.splitlines():
    f,_,t=l.split(':',2); inc.setdefault(os.path.basename(t[10:-1]),set()).add(f)
def users(h):
    seen=set(); st=[h]; c=set()
    while st:
        for f in inc.get(st.pop(),()):
            if f.endswith('.cpp'): c.add(f)
            elif f not in seen: seen.add(f); st.append(os.path.basename(f))
    return c
for K in sys.argv[1:]:
    d=f'{L}/in/{K}/hdr'
    for h in sorted(os.listdir(d)):
        p=subprocess.run(['git','ls-files',f'rebuild/include/*{h}'],capture_output=True,text=True).stdout.split(); p=[x for x in p if x.endswith('/'+h)]
        n=open(d+'/'+h).read().split('\n')
        if not p: print(K,h,'new'); continue
        o=open(p[0]).read().split('\n'); A=lambda t:[(i,x.strip()) for i,x in enumerate(t,1) if re.search(r'FABLE_STATIC_ASSERT|__LINE__',x) and not x.lstrip().startswith(('//','#define'))]
        a=A(o); b=A(n); moved=[(x[0],y[0]) for x,y in zip(a,b) if x[0]!=y[0]]
        print(K,h,'users',len(users(h)),'lines',len(n)-len(o),'asserts',len(a),'moved',len(moved),'first',moved[:1])
