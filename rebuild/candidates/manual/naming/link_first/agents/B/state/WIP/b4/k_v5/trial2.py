import re,os,subprocess,shutil,glob
B='/opt/fable_lane/p9_b4/'; W=B+'w2/'; PS=open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
ss={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'rebuild/oracles/self_symbols.tsv',encoding='utf-8') if '\t' in l}
for d in 'src2','new2','head2': os.makedirs(B+'k_v5/'+d,exist_ok=True)
rows=[]
for l in open(B+'x/v4/auto2.log'):
    if '=RELOCATION_MATCH' not in l: continue
    a=l.split()[0]; v=re.search(r'(\w)=RELOCATION_MATCH',l)[1]; p=B+'x/v4/c_%s_%s.cpp'%(a,v); t=open(p).read(); new=re.search(r'// Leaf: (\S+)',t)[1]
    f=glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a); h=open(f[0],errors='replace').read(); m=re.search(r"\[pscustomobject\]@\{[^}]*?Address = '%s'[^}]*\}"%a,PS,re.I); cf=re.search(r"CompilerFlags = '([^']*)'",m[0]) if m else None
    fl=[x for x in (cf[1] if cf else '').split() if x not in('/O2','/Oy','/W3')]
    lf=re.search(r'^// Leaf:\s*(\S+)',h,re.M); old=ss.get(a) or (lf[1] if lf else '-')
    sh='shared' if 'fable_containers.h' in h else 'local'
    if old==new: print(a,'SAME',fl,sh); continue
    shutil.copy(p,B+'k_v5/src2/%s.cpp'%a)
    g=subprocess.run(['bash',B+'k_v4/t.sh',B+'k_v5/src2/%s.cpp'%a,a],capture_output=True,text=True,env=dict(os.environ,XT='w2',E='1')).stdout.split()[2]
    ob=B+'try/%s_%s/%s.obj'%(a,a,a)
    if os.path.exists(ob): shutil.copy(ob,B+'k_v5/new2/%s.obj'%a)
    subprocess.run(['nice','python3','-I',W+os.environ['LT']+'/c32x/fx/cc.py',os.path.relpath(f[0],W),B+'k_v5/head2/%s.obj'%a]+fl,cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1]),capture_output=True)
    rows.append((a,old,new,a)); print(a,g,fl,sh,os.path.exists(B+'k_v5/head2/%s.obj'%a),old[:100],flush=True)
open(B+'k_v5/HAND2.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(r)+'\n' for r in rows))
