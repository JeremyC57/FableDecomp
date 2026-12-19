import sys,os,glob,subprocess
sys.path.insert(0,'tools/decomp_pipeline'); import verify_and_land as V
for k in sys.argv[1:]:
    for f in sorted(glob.glob(os.environ['S']+'/p9_lf1/kits/%s/src/*.cpp'%k)):
        a=os.path.basename(f)[:8]; test=f.endswith('_test.cpp')
        g=glob.glob('rebuild/%s/*/*/*_%s%s.cpp'%('tests' if test else 'src/compiled',a,'_test' if test else ''))
        head=open(g[0],errors='replace').read() if g else ''
        new=set(V.shared_header_redefinitions(open(f,errors='replace').read()))-set(V.shared_header_redefinitions(head))
        if new: print(k,os.path.basename(f),sorted(new))
