# cc12.py ADDR [SRC_OVERRIDE] : compile HEAD text and the worktree text of a row at its own path with its catalog flags (gate reading:
# drop /O2 /Oy /W3 and `none`); objects to $D/headobj/A.obj and $D/newobj/A.obj. Run from the worktree root. Prints A head_rc new_rc secs.
import os, sys, re, subprocess, time
S=os.environ['S']; D=S+'/p4b/r7fix12'; ROOT=os.getcwd(); LT=ROOT+'/tools/decomp_pipeline/linux_lane/lane_tools'
sys.path.insert(0, LT+'/naming_batch'); import census_pairs as CP
a=sys.argv[1]; kv=CP.catalog(ROOT)[a]; sp='rebuild/src/compiled/'+kv['Source']
fl=[f for f in kv.get('CompilerFlags','').split() if f not in ('/O2','/Oy','/W3','none')]
def cc(o):
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['python3','-I',LT+'/c32x/fx/cc.py',sp,o]+fl,capture_output=True,text=True)
    if r.returncode or not os.path.exists(o): open(o+'.log','w').write(r.stdout+r.stderr)
    return int(r.returncode==0 and os.path.exists(o))
t=time.time(); new=open(sp,'rb').read()
head=subprocess.run(['git','show','HEAD:'+sp],capture_output=True).stdout
ho=D+'/headobj/%s.obj'%a; no=D+'/newobj/%s.obj'%a
try:
    if not (os.path.exists(ho) and os.environ.get('KEEPHEAD')):
        open(sp,'wb').write(head); h=cc(ho)
    else: h=1
finally: open(sp,'wb').write(new)
n=cc(no)
print(a,h,n,'%.0fs'%(time.time()-t),' '.join(fl) or '-', flush=True)
