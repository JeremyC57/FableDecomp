"""rb.py ARGS : runs respell_batch.py unchanged; when the build stops at an open hand-over of names it also prints why each row went back (the list the tool has not written yet)"""
import os,sys,runpy
D=os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'; sys.path.insert(0,D); sys.argv=[D+'/respell_batch.py']+sys.argv[1:]
import respell_batch as R
o=R.handover_open
def h(*a,**k):
    r=o(*a,**k); f=sys._getframe(1).f_locals
    if r and 'left' in f:
        for ln,w in f['left']: print('LEFT',ln.get('owner'),str(w)[:400],flush=True)
    return r
R.handover_open=h; sys.exit(R.main())
