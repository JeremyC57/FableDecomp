# the four outside rows whose used copy differed only by the letter in my check: compiled with the kit's header, copy against home
import os,sys,subprocess
S=os.environ['S'];L=os.environ['L'];F=L+'/r/C_FILLINSERT_1/'; sys.path.insert(0,L+'/r/C_TESTS_3'); import tl
W=tl.W; C=W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'
R3='?resize@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEXIABVC3DVector@@@Z'; G='?resize@?$vector@V?$CCountedPointer@VC3DGroup2@@@@V?$allocator@V?$CCountedPointer@VC3DGroup2@@@@@std@@@std@@QAEXIABV?$CCountedPointer@VC3DGroup2@@@@@Z'
for a,h,s in (('0080fd90','0075c040',R3),('00b1a870','0075c040',R3),('00b22670','0075c040',R3),('00a90d60','00a985a0',G)):
    p=[f for f in tl.FL if f.endswith('_%s.cpp'%a)][0]; c=F+'v/%s_k.cpp'%a; o=F+'v/%s_k.obj'%a; open(c,'w',encoding='latin-1').write(tl.head(p))
    if os.path.exists(o): os.unlink(o)
    subprocess.run(['timeout','100','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',c,o]+tl.flags(a)+['-I'+F+'inc','-I'+W+'/rebuild/include'],capture_output=True)
    r=subprocess.run(['python3','-I',C,s,F+'e/%s.obj'%h,o],capture_output=True,text=True).stdout.strip().split('\n'); print(a,h,tl.flags(a),r[-1],r[1] if len(r)>1 else '',flush=True)
