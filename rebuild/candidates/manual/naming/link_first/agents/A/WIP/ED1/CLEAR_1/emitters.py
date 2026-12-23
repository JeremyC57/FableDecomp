"""emitters.py : for the rows whose tree-clear copy differs from its size-form home: which landed rows emit the identical copy (comdat_cmp), is the row's copy unreferenced"""
import os,sys,json,glob,subprocess
W=os.environ['W']; L=os.environ['L']; sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import respell_batch as R
E=json.load(open(L+'/emitters.json')); O=L+'/cobj'; os.makedirs(O,exist_ok=True); T=W+'/tools/decomp_pipeline/linux_lane/lane_tools/'
for s,((a,h),em) in E.items():
    n=L+'/hobj_E1_CLEAR_1/%s.new.obj'%a; r=[]
    for c in em:
        o=O+'/%s.obj'%c; f=glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(c[:2],c[2:4],c))[0]
        if not os.path.exists(o): subprocess.run(['timeout','120','nice','-n','10',sys.executable,'-I',T+'c32x/fx/cc.py',f,o]+subprocess.run([sys.executable,os.environ['KEEP']+'/fl.py',c],capture_output=True,text=True).stdout.split(),capture_output=True)
        q=subprocess.run([sys.executable,T+'coordinator/kit/comdat_cmp.py',s,n,o],capture_output=True,text=True); r.append(c+(':IDENTICAL' if q.returncode==0 else ':differs'))
    print(a,'home',h,'unreferenced' if R.unreferenced_copy(n,s) else 'REFERENCED',' '.join(r))
