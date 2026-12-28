import os,sys,subprocess,glob
L=os.environ['L'];S=os.environ['S'];H=glob.glob(L+'/v12/kt/head_*')[0]; sys.path[:0]=[L+'/t']
import cmpx
CC=H+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py'
N={'005faba0':'?IsThingAsPosBeingDrawn@CTCInventoryMap@@IBE_NABVC3DVector@@@Z','005fbaa0':'?GetRelativePosOnMiniMap@CTCInventoryMap@@IBEXAAVCRegion@@ABVC3DVector@@AAVC2DVector@@@Z','005fe840':'?ConstructRegionExitMarkers@CTCInventoryMap@@AAEXPAVCComponent@NUISystem@@AAVCRegion@@@Z','00603000':'?CreateMiniMapMarkers@CTCInventoryMap@@QAEXPAVCComponent@NUISystem@@AAVCRegion@@@Z'}
for s in sys.argv[1:]:
    o=s[:-4]+'.obj'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run([sys.executable,'-I',CC,os.path.abspath(s),os.path.abspath(o),'-I'+S+'/cb1tmp/mp/inc','-I'+H+'/rebuild/include'],capture_output=True,text=True,cwd=H,env=dict(os.environ,FABLE_ROOT=H,FABLE_REPO=H))
    if not os.path.exists(o): print(s,'NOOBJ',(r.stdout+r.stderr)[:1500]); continue
    print(s,*[(a,cmpx.cmpr(a,o,n)) for a,n in N.items()])
