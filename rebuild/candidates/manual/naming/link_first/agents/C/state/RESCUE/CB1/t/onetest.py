"""onetest.py WORKDIR INCDIR TEST.cpp...: compile, link and run single tests with verify_and_land.behaviour_of; INCDIR is searched first ("../src/compiled/.." is read from there)"""
import sys,os,re; sys.dont_write_bytecode=True; from pathlib import Path
W=os.environ['FABLE_ROOT']; sys.path.insert(0,W+'/tools/decomp_pipeline'); import verify_and_land as V
w=Path(sys.argv[1]).resolve(); w.mkdir(parents=True,exist_ok=True); e=V.env()
o=V.cl
def cl(a,e_):
    a=a[:1]+['-I'+str(Path(sys.argv[2]).resolve())]+a[1:]; r=o(a,e_)
    if r.returncode: print('\n'.join(x[:300] for x in r.stdout.splitlines() if 'error' in x)[:1500])
    return r
V.cl=cl; rt=V.run_tool
def run(x,a,e_):
    r=rt(x,a,e_)
    if r.returncode and 'link' in str(x): print('\n'.join(y[:300] for y in r.stdout.splitlines() if 'error' in y)[:1500])
    return r
V.run_tool=run
for t in sys.argv[3:]:
    s=open(t).read(); a=re.search(r'([0-9a-f]{8})_test\.cpp$',t)[1]; print(a,V.behaviour_of(s,a,'PASS_'+a if 'PASS_'+a in s else a+'_TEST PASS',w,e,os.environ.get('ROWOBJ')))   # ROWOBJ: the row's object, linked when the test alone does not link
