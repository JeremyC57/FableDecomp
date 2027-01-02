"""final.py : the final texts of st/ compiled with the kit's header, every function of each object beside its landed home in Fable.exe, with the head object for comparison"""
import os,sys,glob,subprocess; sys.path.insert(0,os.environ['L']+'/kit_USED4'); sys.argv=['x','x','x']; import tr; from tr import Z7,funcs,SS,W; K=os.environ['L']+'/kit_C_USED_4B/'; bad=0
def cc(f,o,ov):
    os.path.exists(o) and os.remove(o); e=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]); ov and e.update(FABLE_HDR_OVERLAY=K+'st/rebuild/include')
    r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',f,o],cwd=W,env=e,capture_output=True,text=True); return funcs(o) if os.path.exists(o) else print(f,(r.stdout+r.stderr)[-900:])
for f in sorted(glob.glob(K+'st/rebuild/src/compiled/*/*/*.cpp')):
    a=f[-12:-4]
    if a=='00676ad0': continue
    H=cc(f.replace(K+'st/',W),K+'o/h_%s.obj'%a,0); F=cc(f,K+'o/%s.obj'%a,1); print('== %s head %d functions, kit %d; gone %s'%(a,len(H),len(F),' '.join(k[:70] for k in H if k not in F) or '-'))
    for z in F:
        h=SS.get(z); m=(Z7.eq(F[z][1],F[z][2],int(h,16)) or 'EQ') if h else 'no home'; print('  %-4s sel %s %4d %s %-40s %s'%('old' if z in H and H[z][1:]==F[z][1:] else 'chg' if z in H else 'new',F[z][0],len(F[z][1]),h,str(m)[:40],z[:120]))
    OWN={'00452045':'??$Transfer@W4ETutorialCategory@@@CPersistContext@@QAEXAAW4ETutorialCategory@@@Z','0040fef0':'?TransferBinaryIn@?$CPersistTraits@W4ETutorialCategory@@@@QAEXAAVCMemoryDataInputStream@@AAW4ETutorialCategory@@@Z','00450ba0':'??1CThingComponentSet@@QAE@XZ'}
    own=OWN.get(a) or [k for k in F if 'Transfer' in k and k.startswith('?Transfer') and F[k][0]!=2][0]; print('  self',Z7.eq(F[own][1],F[own][2],int(a,16)) or 'EQ')
