"""copies.py KEEPFOLDER HOBJDIR PAIRFILE : for every HOME:COPY pair: compile the copy row at HEAD once ($L/cobj), compare its COMDAT of the home's new name with the home's new object; prints EQUAL / JUMP / DIFFERS, size, used or not, and the order_link verdict of the differing ones"""
import os,re,sys,struct,subprocess,glob,csv
W=os.environ['W']; L=os.environ['L']; sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import respell_batch as R
K=os.environ['KEEP']+'/'+sys.argv[1]; H=sys.argv[2]; O=L+'/cobj'; os.makedirs(O,exist_ok=True); T=W+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py'
kit=glob.glob(K+'/E4_*.tsv')[0]; N={l.split('\t')[0]:l.split('\t')[5] for l in open(kit) if l.count('\t')>5}
P=[l.strip().split(':') for l in open(sys.argv[3]) if ':' in l]; seen={}
def fn(p,s):
    D=open(p,'rb').read(); S,y=coff(p); v=[x for x in y.values() if x['name']==s and x['sec']>0]
    if not v: return None
    k=v[0]['sec']-1; sz,pr=struct.unpack_from('<II',D,20+40*k+16); b=bytearray(D[pr:pr+sz]); r=[]
    for ra,i,t in S[k]['rel']: b[ra:ra+4]=b'\0\0\0\0'; r.append((ra,y[i]['name']))
    return bytes(b),r
bad=[]; n={}
for h,c in P:
    if c not in seen:
        o=O+'/%s.obj'%c; f=glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(c[:2],c[2:4],c))[0]; g=subprocess.run([sys.executable,os.environ['L']+'/tools/fl.py',c],capture_output=True,text=True).stdout.split()
        if not os.path.exists(o): subprocess.run(['timeout','120','nice','-n','10',sys.executable,'-I',T,f,o]+g,capture_output=True)
        seen[c]=o
    s=N[h]; a=fn(H+'/%s.new.obj'%h,s); b=fn(seen[c],s) if os.path.exists(seen[c]) else None
    if b is None: v='NOT IN THE OBJECT NOW'
    elif a==b: v='EQUAL'
    else: v='JUMP to '+b[1][0][1][:40] if b[0][:1]==b'\xe9' and len(b[0])==5 else 'DIFFERS'
    n[v.split(' to')[0]]=n.get(v.split(' to')[0],0)+1
    if v not in('EQUAL','NOT IN THE OBJECT NOW'):
        u='not used' if R.unreferenced_copy(seen[c],s) else 'USED'; q=subprocess.run([sys.executable,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/order_link.py',h+':'+c],capture_output=True,text=True); w=re.search(r'in the wrong order now: (\d+)',q.stdout); print('\t'.join((h,c,v,'%d bytes (home %d)'%(len(b[0]),len(a[0])),u,'order right' if q.returncode==0 else 'order WRONG now ('+q.stdout.strip()[-120:]+')')),flush=True)
print(n)
