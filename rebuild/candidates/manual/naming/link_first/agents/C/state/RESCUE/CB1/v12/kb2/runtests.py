"""onetest.py WORKDIR INCDIR TEST.cpp...: compile, link and run single tests with verify_and_land.behaviour_of;  searched first ("../src/compiled/.." is read from there)"""
import sys,os,re; sys.dont_write_bytecode=True; from pathlib import Path
W=os.environ['FABLE_ROOT']; sys.path.insert(0,W+'/tools/decomp_pipeline'); import verify_and_land as V
w=Path(os.environ['L']+'/v12/kb2/tw').resolve(); w.mkdir(parents=True,exist_ok=True); e=V.env()
o=V.cl
def cl(a,e_):
    a=a[:1]+['-I'+str(Path(os.environ['L']+'/v12/kb2/new/rebuild/include').resolve())]+a[1:]; r=o(a,e_)
    if r.returncode: print('\n'.join(x[:300] for x in r.stdout.splitlines() if 'error' in x)[:1500])
    return r
V.cl=cl; rt=V.run_tool
def run(x,a,e_):
    r=rt(x,a,e_)
    if r.returncode and 'link' in str(x): print('\n'.join(y[:300] for y in r.stdout.splitlines() if 'error' in y)[:1500])
    return r
V.run_tool=run

cat=open(W+'/rebuild/build_candidates.ps1',encoding='latin-1').read(); P={}; C={}; import glob,subprocess; X=os.environ['L']+'/v12/kb2'
for m in re.finditer(r"@\{([^{}]*?Address = '([0-9a-f]{8})'.*?)\n\s*\}",cat,re.S):
    q=re.search(r"PassPattern = '([^']*)'",m[1]); P[m[2]]=q[1] if q else None; C[m[2]]=m[1]
bad=0
for t in sys.argv[1:]:
    a=re.search(r'([0-9a-f]{8})_test\.cpp$',t)[1]; r=V.behaviour_of(open(os.environ['L']+'/v12/kb2/new/'+t,encoding='latin-1').read(),a,P.get(a) or a+'_TEST PASS',w,e); 
    if r=='LINK_FAIL':
        s=glob.glob(X+'/new/rebuild/src/compiled/*/*/*_'+a+'.cpp')
        c=re.search(r"CompilerFlags = '([^']*)'",C[a]); fl=[f for f in (c[1].split() if c else []) if f not in('/O2','/Oy','/W3')]
        ob=Path(X+'/tw/'+a+'.s.obj'); subprocess.run(['python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',s[0],str(ob),'-I'+X+'/new/rebuild/include']+fl,capture_output=True)
        r=V.behaviour_of(open(X+'/new/'+t,encoding='latin-1').read(),a,P.get(a) or a+'_TEST PASS',w,e,ob)+' (linked with the row)'
    if not r.startswith('PASS'): bad+=1
    print(a,r,flush=True)
print('tests',len(sys.argv)-1,'not PASS',bad)
