"""cand.py : account C's drafts for the rows of U3/rows as trial stages w/U3c1, w/U3c2 .. (after ED7's cand.py)"""
import glob,os,shutil
S=os.environ['S']; R=S+'/wt_ed2/rebuild/candidates/manual/naming/link_first/agents/C/state/COPY_RESEARCH/'; X=S+'/lanes/ED2/snap/'; rows=open(S+'/keep/ED6/U3/rows').read().split(); G=glob.glob(R+'**/*.cpp',recursive=True); H={}
for a in rows:
    src=glob.glob(X+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; cur=open(src,errors='replace').read(); seen=[cur.replace('\r','')]; i=0; out=[]
    for p in sorted([p for p in G if p.endswith(a+'.cpp')],key=lambda p:('mended' not in p,p)):
        t=open(p,errors='replace').read().replace('\r','')
        if t in seen: continue
        seen.append(t); i+=1; q='w/U3c%d/'%i+src[len(X):]; os.makedirs(os.path.dirname(q),exist_ok=True); shutil.copy(p,q); H.setdefault(i,[]).append(a); out.append('c%d=%s'%(i,p[len(R):].replace('root/tmp1/cp/','')))
    print(a,' ; '.join(out) or 'NO DRAFT')
for i,r in H.items(): open('w/U3c%d/rows'%i,'w').write('\n'.join(r)+'\n'); print('stage c%d'%i,len(r))
