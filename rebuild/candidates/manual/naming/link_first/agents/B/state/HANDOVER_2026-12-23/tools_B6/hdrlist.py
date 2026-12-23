"""hdrlist.py KDIR [KITOUT]: rows whose NEW text carries a header-policy warning (local class that has a shared header) against KITOUT/HDR_AS_HEAD.txt; gate step 4 grades strictly every row that is not listed there"""
import os,sys,subprocess
R='LANEROOT/p9_b6/wt3'; K=os.path.abspath(sys.argv[1]); O=sys.argv[2] if len(sys.argv)>2 else None; os.chdir(R)
sys.path[:0]=[R+'/tools/decomp_pipeline',R+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit',R+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator']
import hdr_gate as HG
cat=HG.catalog(); L=set(open(O+'/HDR_AS_HEAD.txt').read().split()) if O and os.path.exists(O+'/HDR_AS_HEAD.txt') else set(); bad=0; W=set()
for f in sorted(os.listdir(K+'/thin')):
    a=f[:8]; h=subprocess.run(['git','ls-files','rebuild/src/*_%s.cpp'%a],capture_output=True,text=True).stdout.strip()
    hb=subprocess.run(['git','show','HEAD:'+h],capture_output=True).stdout.decode('utf-8','replace'); m=HG.module_of(h,cat)
    n=HG.warnings(open(K+'/thin/'+f,errors='replace').read(),h,m); b=HG.warnings(hb,h,m)
    if n: W.add(a); print(a,'warnings',len(n),'at HEAD',len(b),'listed' if a in L else 'NOT LISTED','GAINED' if n-b else '','; '.join(sorted(map(str,n)))[:200]); bad+=a not in L
print('hdrlist:',len(W),'rows with a warning,',bad,'not in HDR_AS_HEAD.txt; listed without a warning now:',' '.join(sorted(L-W)) or '-')
sys.exit(1 if O and bad else 0)
