"""rt.py KITDIR ROW[=SOURCE].. : runs the test st/ of each row with an object compiled from st/ (or from SOURCE)"""
import sys,os,glob,re,io,contextlib,shutil; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; sys.path.insert(0,W+'tools/decomp_pipeline'); import verify_and_land as V; from pathlib import Path
K=os.path.abspath(A[0]); V.use_toolset('')
def obj(src,out,inc):
    env=dict(os.environ,C32X_TOOLSET='',FABLE_HDR_OVERLAY=inc); q=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',src,out],cwd=W,capture_output=True,text=True,env=env); return q.returncode and (q.stdout+q.stderr)[-500:]
def pat(a): return re.search(r"Address = '%s'.*?PassPattern = '([^']*)'"%a,open(W+'rebuild/build_candidates.ps1',encoding='utf-8',errors='replace').read(),re.S)[1]   # the catalog's own pass text, as the gate reads it
def run(a,o):
    t=open(glob.glob(K+'/st/rebuild/tests/*/*/*_%s_test.cpp'%a)[0],encoding='latin1').read(); w=Path(K+'/rt_%s'%a); shutil.rmtree(w,ignore_errors=True); w.mkdir(); os.environ['FABLE_HDR_OVERLAY']=K+'/st/rebuild/include'; e=io.StringIO()
    with contextlib.redirect_stderr(e): r=V.behaviour_of(t,a,pat(a),w,V.env(),o)
    x=''.join(open(f,errors='replace').read()[-700:] for f in glob.glob(str(w)+'/*.log')+glob.glob(str(w)+'/*.txt')); shutil.rmtree(w); return r,(e.getvalue()+x)[-1200:]
if __name__=='__main__':
    for z in A[1:]:
        a,_,s=z.partition('='); r,x=run(a,s); print(a,r,'' if r=='PASS' else x,flush=True)
