# gen.py : draft C6 _M_clear self-row ports (port/<a>.cpp) from c6_selfother.tsv; prints addr, T, status
import os,re,sys,glob
S=os.environ['S']; W=S+'/wt_p4b8'; D=S+'/p4b/stl2'
out=[]
for l in open(S+'/p4b/c6_selfother.tsv'):
    q=l.rstrip('\n').split('\t'); a,can=q[0],q[4]
    if not can.startswith('?_M_clear@?$vector@'): continue
    m=re.match(r'\?_M_clear@\?\$vector@(.*?)V\?\$allocator@',can); t=m.group(1) if m else ''
    decl=''; T=None
    if t=='K': T='unsigned long'
    elif re.fullmatch(r'W4(\w+)@@',t): T=t[2:-2]; decl=f'enum {T} {{}};\n'
    elif t=='_N': T='bool'
    elif re.fullmatch(r'[VU](\w+)@@',t):
        T=t[1:-2]; h=f'{W}/rebuild/include/engine/{T}.h'
        if os.path.exists(h): decl=f'#include "engine/{T}.h"\n'
        else: T=None
    if not T: print(a,t,'SKIP'); continue
    f=glob.glob(f'{W}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')[0]
    head=open(f,encoding='utf-8',errors='replace').read()
    prag=''.join(x+'\n' for x in re.findall(r'^#pragma optimize\([^)]*\)',head,re.M))
    txt=prag+'#include "rebuild_abi.h"\n#include "stlport/fable_containers.h"\n'+decl+f'\ntemplate void std::vector<{T} >::_M_clear();\n'
    open(f'{D}/port/{a}.cpp','w').write(txt); out.append(a); print(a,T,'OK')
open(D+'/gen_ok.txt','w').write('\n'.join(out)+'\n')
