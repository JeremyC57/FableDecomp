import os,subprocess,sys
S='/opt/fable_lane/p9_b4/'; sys.path.insert(0,S+'lh'); from st import defs
L=[l.split() for l in open(S+'newany.txt')]; seen={}
KT=S+'w2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'
full={}
for r,a,_,h,_,k,z,s in L:
    if h not in seen:
        o=S+'lh/w/%s_H/%s.obj'%(h,h)
        if not os.path.exists(o): subprocess.run(['python3',S+'lh/t.py',h,'HEAD','H'],capture_output=True)
        seen[h]=dict((n,k2) for n,k2,_ in defs(o)) if os.path.exists(o) else {}
    n=[x for x,_,_ in defs(S+'k10/f/%s/%s.obj'%(a,a)) if x.startswith(s)][0]
    v=subprocess.run(['python3',KT,n,S+'lh/w/%s_H/%s.obj'%(h,h),S+'k10/f/%s/%s.obj'%(a,a)],capture_output=True,text=True).stdout.strip().split('\n')[-1][:50]
    print(r,a,'home',h,'home is',seen[h].get(n,'NOT DEFINED'),v,s[:70],flush=True)
