import re,os,subprocess,shutil,glob
B='/opt/fable_lane/p9_b4/'; W=B+'w2/'
ss={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'rebuild/oracles/self_symbols.tsv',encoding='utf-8') if '\t' in l}; rows=[]
for p in sorted(glob.glob(B+'k_v4/src/*.cpp')):
    a=os.path.basename(p)[:-4]; t=open(p).read(); new=re.search(r'// Leaf: (\S+)',t)[1]
    f=glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a); h=open(f[0],errors='replace').read()
    old=ss.get(a) or re.search(r'^// Leaf:\s*(\S+)',h,re.M)[1]
    o=subprocess.run(['bash',B+'k_v4/t.sh',p,a],capture_output=True,text=True,env=dict(os.environ,XT='w2',E='1')).stdout
    ob=B+'try/%s_%s/%s.obj'%(a,a,a)
    if os.path.exists(ob): shutil.copy(ob,B+'k_v4/new/%s.obj'%a)
    m=re.search(r'^//\s*Flags:\s*(.*)',h,re.M); fl=m[1].split() if m else []
    subprocess.run(['nice','python3','-I',W+os.environ['LT']+'/c32x/fx/cc.py',os.path.relpath(f[0],W),B+'k_v4/head/%s.obj'%a]+fl,cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1]),capture_output=True)
    rows.append((a,old,new,a)); print(o.split('\n')[0][:40],os.path.exists(B+'k_v4/head/%s.obj'%a),old[:90],'=>',new[:90],'\n'.join(x[:150] for x in o.split('\n')[1:4]),flush=True)
open(B+'k_v4/HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(r)+'\n' for r in rows))
