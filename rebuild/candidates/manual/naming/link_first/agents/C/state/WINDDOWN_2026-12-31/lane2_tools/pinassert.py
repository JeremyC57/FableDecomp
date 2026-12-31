"""pinassert.py KIT (cwd: the tree at HEAD) : FABLE_STATIC_ASSERT lines of r/KIT/inc that stand on another line than at HEAD keep HEAD's number (FABLE_STATIC_ASSERT_AT). The work is done by the
repo's lane_merge/pin_asserts.py; headers that HEAD does not have stay as they are. 2026-12-28: written anew after I overwrote the first one by mistake; called by rehd.sh and hk.sh."""
import os,sys,subprocess,tempfile
S='/tmp/claude-0/s/912842151751/scratchpad/'; I=S+'lanes/CB2/r/%s/inc'%sys.argv[1]; P=S+'wt_coord/tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/pin_asserts.py'
if not os.path.isdir(I): raise SystemExit(0)
with tempfile.TemporaryDirectory(dir=S+'lanes/CB2/tmp') as T:
    hs=[]
    for d,_,fs in os.walk(I):
        for f in sorted(fs):
            r=os.path.relpath(d+'/'+f,I)
            if not r.endswith('.h'): continue
            h=subprocess.run(['git','show','HEAD:rebuild/include/'+r],capture_output=True)
            if h.returncode: continue
            os.makedirs(os.path.dirname(T+'/'+r) or T,exist_ok=True); open(T+'/'+r,'wb').write(h.stdout); hs.append(r)
    if hs:
        old={r:(open(I+'/'+r,'rb').read(),os.stat(I+'/'+r)) for r in hs}
        o=subprocess.run([sys.executable,P,T,I]+hs,capture_output=True,text=True); sys.stderr.write(o.stderr)
        for r,(b,m) in old.items():   # 2026-12-30: an unchanged header keeps its time, else copychk.sh calls every trial object older than the header
            if open(I+'/'+r,'rb').read()==b: os.utime(I+'/'+r,ns=(m.st_atime_ns,m.st_mtime_ns))
        for l in o.stdout.split('\n'):
            if l and not l.rstrip().endswith('pinned 0') and not l.endswith('total pinned 0'): print('PINASSERT',l)
        if o.returncode: raise SystemExit(o.returncode)
