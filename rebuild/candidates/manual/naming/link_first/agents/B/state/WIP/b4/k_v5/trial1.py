"""trial objects on w2 (HEAD) of the new vector homes, HEAD objects, HAND.tsv"""
import re,os,subprocess,shutil
B='/opt/fable_lane/p9_b4/'; W=B+'w2/'
s=open(B+'x/v4/scan.py').read(); exec(s[:s.index('for f in r:')])
import glob
rows=[]
for l in open(B+'x/v4/auto.log'):
    if ' RELOCATION_MATCH' not in l: continue
    q=l.split(); a,v=q[0],q[2]; p=B+'x/v4/a_%s_%s.cpp'%(a,v); t=open(p).read(); new=re.search(r'// Leaf: (\S+)',t)[1]
    f=glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a); h=open(f[0],errors='replace').read()
    old=ss.get(a) or re.search(r'^// Leaf:\s*(\S+)',h,re.M)[1]
    if old==new: continue
    src=B+'k_v5/src/%s.cpp'%a; shutil.copy(p,src)
    o=subprocess.run(['bash',B+'k_v4/t.sh',src,a],capture_output=True,text=True,env=dict(os.environ,XT='w2',E='1')).stdout; g=o.split()[2]
    ob=B+'try/%s_%s/%s.obj'%(a,a,a)
    if os.path.exists(ob): shutil.copy(ob,B+'k_v5/new/%s.obj'%a)
    m=re.search(r"Address = '%s'.*?CompilerFlags = '([^']*)'"%a,open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read(),re.S|re.I)
    fl=[x for x in re.search(r'^//\s*Flags:\s*(.*)',h,re.M)[1].split()] if re.search(r'^//\s*Flags:\s*(.*)',h,re.M) else []
    subprocess.run(['nice','python3','-I',W+os.environ['LT']+'/c32x/fx/cc.py',os.path.relpath(f[0],W),B+'k_v5/head/%s.obj'%a]+fl,cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1]),capture_output=True)
    rows.append((a,old,new,a)); print(a,g,os.path.exists(B+'k_v5/head/%s.obj'%a),flush=True)
open(B+'k_v5/HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(r)+'\n' for r in rows))
