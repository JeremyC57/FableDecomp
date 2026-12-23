# hard.py KIT HAND : rows of the build's work folder whose object is not HEAD's under its map and that have no HAND line (the builder refuses them, five at a time)
import os,sys,re,subprocess,glob
O=os.environ['KITS']+'/'+sys.argv[1]+'/_work/obj'; R=os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/'
hand={l[:8] for l in open(sys.argv[2])}; n=0
for h in sorted(glob.glob(O+'/*.head.obj')):
    a=os.path.basename(h)[:8]; m=O+'/%s.map'%a; q=O+'/%s.new.obj'%a
    if a in hand or not os.path.exists(q): continue
    n+=1; r=subprocess.run(['python3',R+'coordinator/objeq_rename.py',h,q]+([m] if os.path.exists(m) else []),capture_output=True,text=True)
    if r.returncode: print(a,'map' if os.path.exists(m) else 'nomap',[l[:110] for l in r.stdout.split('\n') if 'only in' in l][:4])
print(n,'rows without a HAND line looked at')
