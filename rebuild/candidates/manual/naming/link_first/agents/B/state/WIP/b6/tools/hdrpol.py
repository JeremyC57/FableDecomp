"""hdrpol.py KDIR.. : header-policy warnings a kit's thin sources or tests gain over HEAD (as the builder's step 1), before a build; reads wt3"""
import os,sys,subprocess
R='/opt/fable_lane/p9_b6/wt3'; os.chdir(R); sys.path[:0]=[R+'/tools/decomp_pipeline',R+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit',R+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator']
import hdr_gate as HG
cat=HG.catalog(); n=0
for k in sys.argv[1:]:
    for d,g in (('thin','rebuild/src/*_%s.cpp'),('tests','rebuild/tests/*_%s_test.cpp')):
        p='/opt/fable_lane/p9_b6/%s/%s'%(k,d)
        for f in sorted(os.listdir(p)) if os.path.isdir(p) else []:
            a=f[:8]; h=subprocess.run(['git','ls-files',g%a],capture_output=True,text=True).stdout.strip()
            hb=subprocess.run(['git','show','HEAD:'+h],capture_output=True).stdout.decode('utf-8','replace'); nt=open(p+'/'+f,errors='replace').read(); n+=1
            for w in sorted(HG.warnings(nt,h,HG.module_of(h,cat))-HG.warnings(hb,h,HG.module_of(h,cat))): print(k,a,d,w)
print('checked',n)
