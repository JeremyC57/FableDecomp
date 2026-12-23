"""drop every #define / #include line a row does not need: still RELOCATION_MATCH and the same NEQ lines and no new external pick-any name"""
import os,subprocess,re,shutil
B='/opt/fable_lane/p9_b4/'
def go(t,a):
    p=B+'x/v4/m_%s.cpp'%a; open(p,'w').write(t)
    d=B+'try/m_%s_%s'%(a,a); shutil.rmtree(d,ignore_errors=True)
    subprocess.run(['timeout','-k','2','25','bash',B+'k_v4/try.sh',p,a],capture_output=True,text=True,env=dict(os.environ,XT='w2'))
    x=open(d+'/out').read() if os.path.exists(d+'/out') else ''; o=['RELOCATION_MATCH' if re.search(r'^grade (RELOCATION_)?MATCH ',x,re.M) else '-']+sorted(' '.join(l.split()[2:]) for l in x.split('\n') if re.match(r'\s+NEQ',l))
    ob=B+'try/m_%s_%s/%s.obj'%(a,a,a)
    y=subprocess.run(['llvm-nm','--defined-only','-j',ob],capture_output=True,text=True).stdout.split() if os.path.exists(ob) else ['x']
    return ('RELOCATION_MATCH' in o[0], tuple(x for x in o[1:] if x), {x for x in y if x[0]=='?'})
for a in open(B+'k_v5/ROWS28').read().split():
    if os.path.exists(B+'k_v5/s4/%s.cpp'%a): continue
    L=open(B+'k_v5/s4b/%s.cpp'%a).read().rstrip('\n').split('\n'); g=go('\n'.join(L)+'\n',a); assert g[0],a; dr=[]
    D=[x for x in L if re.search(r'DEF_CLASS_BASE|CCHARSTRING|CDEFSTRINGTABLE|"fable_string',x)]
    for x in [D]+[[x] for x in sorted(L,key=lambda z:z.endswith('_STLP_VECTOR')) if re.match(r'#define|#include "rebuild_abi',x) and x not in D]:
        M=[y for y in L if y not in x]; x=' '.join(x); r=go('\n'.join(M)+'\n',a)
        if r[0] and r[1]==g[1] and r[2]<=g[2]: L=M; dr.append(x)
    open(B+'k_v5/s4/%s.cpp'%a,'w').write('\n'.join(L)+'\n'); print(a,len(dr),[x.replace('FABLE_RETAIL_','')[8:] for x in L if x[:4]=='#def'],flush=True)
print('MINI_DONE')
