"""copies.py : every copy of the seven functions in the landed rows whose text changes with a class planted in engine/CSmallVector.h (equiv_ctl.tsv; the other rows cannot hold one), compiled at the head, beside the address the name has after the kit. Rows whose own source, or a source it includes, names CSmallVector are compiled too (0x006FB8F0 with its text of the kit): a local class of that name makes the same symbols"""
import os,re,sys,subprocess,glob; import mk; from mk import *
def own():
    G={os.path.relpath(f,W+'rebuild/src/compiled') for f in subprocess.run(['grep','-rl','CSmallVector',W+'rebuild/src'],capture_output=True,text=True).stdout.split()}; names={os.path.basename(g) for g in G}; r=set()
    for m in re.finditer(r"Address = '(\w+)'\s+Module = .*?\n\s+Source = '([^']+)'",CAT):
        if m[2] in G: r.add(m[1]); continue
        try: x=open(W+'rebuild/src/compiled/'+m[2],errors='replace').read()
        except OSError: continue
        if 'src/compiled/' in x and any(os.path.basename(i) in names for i in re.findall(r'#include "([^"]+)"',x)): r.add(m[1])
    return r
R=sorted({l.split('\t')[0] for l in open(K+'equiv_ctl.tsv') if re.match(r'[0-9a-f]{8}\t',l)}|own()-set(T)); os.makedirs(K+'em',exist_ok=True); H={v:k for k,v in LEAF.items()}; n=b=m=0; bad=[]
for a in R:
    f=W+'rebuild/src/compiled/'+info(a)[0]; o=K+'em/%s.obj'%a
    if a=='006fb8f0': o=K+'o/006fb8f0.obj'   # its new object, as mk.py compiles it
    if not os.path.exists(o): subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',f,o],cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]),capture_output=True)
    if not os.path.exists(o): print(a,'NO OBJECT'); m+=1; continue
    F=funcs(o)
    for s in F:
        if s in H:
            e=Z7.eq(F[s][1],F[s][2],int(H[s],16)); use=sum(x==s for k in F for _,_,x in F[k][2]); n+=1; b+=bool(e); print('%s %s copy of %s, home %s: %s, %d bytes, used at %d places'%(a,'pick-any' if F[s][0]==2 else 'strong',s[:60],H[s],'DIFFERS' if e else 'equal',len(F[s][1]),use))
print(len(R),'rows compiled,',m,'without object;',n,'copies,',b,'differ')
