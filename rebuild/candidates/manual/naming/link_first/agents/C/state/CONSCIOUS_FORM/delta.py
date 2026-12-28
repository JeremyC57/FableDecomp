import os,re,sys,subprocess,glob,concurrent.futures as cf
S=os.environ['S'];W=os.environ['W']; os.chdir(W)
a,pred=sys.argv[1],sys.argv[2]
src=glob.glob('rebuild/src/compiled/%s/%s/*%s.cpp'%(a[:2],a[2:4],a))[0]
L0=open(src).read().split('\n')
sys.path.insert(0,S+'/tmp1')
def sizes(o):
    r=[]
    for q in ('_GCScriptThing','_G'+pred,'??1'+pred):
        t=subprocess.run(['python3','-I',S+'/tmp1/fdis.py',o,q.replace('??1',''),'??1' if q.startswith('??1') else '??_G'],capture_output=True,text=True).stdout
        m=re.search(r'^## \S+ (\d+)',t,re.M); r.append(m.group(1) if m else '-')
    return '/'.join(r)
def run(j):
    n,t=j; d=S+'/tmp1/ec/d_%s'%a; os.makedirs(d,exist_ok=True); o='%s/%s.obj'%(d,n); f='%s/%s.cpp'%(d,n); open(f,'w').write(t)
    if os.path.exists(o): os.remove(o)
    subprocess.run(['python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',f,o,'/O2','/Oy','/W3'],capture_output=True)
    return n,(sizes(o) if os.path.exists(o) else 'ERR')
J=[('base','\n'.join(L0))]
k=[i for i,l in enumerate(L0) if re.match(r'\s*(#define FABLE_RETAIL|inline |FABLE_FORCEINLINE )',l) and l.count('{')==l.count('}')]
for i in k: J.append(('m%03d'%i,'\n'.join(L0[:i]+['']+L0[i+1:])))
# the function under test cut to an empty body
with cf.ThreadPoolExecutor(5) as ex: R=dict(ex.map(run,J))
print('base',R['base'])
for i in k:
    if R['m%03d'%i]!=R['base']: print(R['m%03d'%i],L0[i][:150])
