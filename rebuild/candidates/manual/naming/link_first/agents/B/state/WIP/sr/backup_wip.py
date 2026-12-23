# backup_wip.py [go]: copy hand-written files of the unfinished kits and of the lane tools into agents/B/state/WIP (text only, no retail / compiler / PDB data, no private data)
import os,re,sys,filecmp,shutil
S='/opt/fable_lane/'; D='/home/user/FableDecomp/rebuild/candidates/manual/naming/link_first/agents/B/state/WIP/'
KITS={'b4':['k_sa','k_v4','k_v5','k_vc'],'b6':['k55','k56','k58','k59','k60'],'b7':['kmv','k31b','k3b','kvt','kfc','kss','kst','kc2','ko4','kip','kch','k35s','kfs','kms','kr4','ksu','krs']}
EXT={'.tsv','.md','.txt','.patch','.py','.sh','.cpp','.h','.json','.tmpl'}; dump=re.compile(rb'\b([0-9a-fA-F]{2} ){12}'); priv=re.compile(rb'dr[i]ve\.google|@gm[a]il',re.I)
pairs=[]
for b,ks in KITS.items():
    for k in ks:
        r0=S+'p9_%s/%s'%(b,k)
        for r,d,f in os.walk(r0):
            dep=os.path.relpath(r,r0).count('/')+(r!=r0); d[:]=[x for x in d if dep<2 and x not in('out','lv','obj','BASE','wt','base','cache','work','run','g','ct','gate','stage','tmp','census','logs','dbg','sdk','step5','vtacc','keep','old1')]
            for x in f: pairs.append((os.path.join(r,x),D+'%s/%s/%s'%(b,k,os.path.relpath(os.path.join(r,x),r0))))
    t=S+'p9_%s/tools'%b
    for x in os.listdir(t): pairs.append((t+'/'+x,D+'%s/tools/%s'%(b,x)))
for b in KITS:
    for x in os.listdir(S+'p9_'+b):
        if x.startswith('STATE') and x.endswith('.md'): pairs.append((S+'p9_%s/%s'%(b,x),D+'%s/%s'%(b,x)))
for x in os.listdir(S+'sr'):
    if x.endswith(('.py','.sh')): pairs.append((S+'sr/'+x,D+'sr/'+x))
n=t=0; skip={}; big=[]; per={}
for p,q in sorted(pairs):
    if not os.path.isfile(p) or os.path.basename(p).startswith(('SDK_MATCH','PDB')) or os.path.islink(p) or os.path.splitext(p)[1] not in EXT: continue
    b=open(p,'rb').read(); w='size' if len(b)>390000 and not p.endswith('edits.patch') else 'bytes' if dump.search(b) else 'private' if priv.search(b) else 'binary' if b'\0' in b[:4000] else None
    if w: skip.setdefault(w,[]).append(p.replace(S,'')); continue
    k='/'.join(q[len(D):].split('/')[:2]); per[k]=per.get(k,0)+len(b); n+=1; t+=len(b)
    if len(b)>390000:   # split a large patch by lines
        L=b.splitlines(True); c=[]; z=0; i=0
        for l in L+[None]:
            if l is None or z+len(l)>380000:
                if 'go' in sys.argv: os.makedirs(os.path.dirname(q),exist_ok=True); open(q+'.part%d'%i,'wb').write(b''.join(c))
                c=[]; z=0; i+=1
            if l is not None: c.append(l); z+=len(l)
        continue
    if 'go' in sys.argv and not(os.path.exists(q) and filecmp.cmp(p,q,False)): os.makedirs(os.path.dirname(q),exist_ok=True); shutil.copyfile(p,q)
print('files',n,'bytes',t); print({k:v//1024 for k,v in sorted(per.items(),key=lambda z:-z[1])[:24]}); [print(w,len(v),v[:9]) for w,v in skip.items()]
