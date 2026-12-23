# bareinline.py KITFOLDER | FILE.. : rows and tests with a bare __forceinline (verify_and_land's NOT_PORTABLE reading, check_portable_spellings.bare_forceinline_lines)
import sys,os,glob
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline'); import check_portable_spellings as C
F=[f for p in sys.argv[1:] for f in (glob.glob(p+'/stage/rebuild/**/*.cpp',recursive=True) if os.path.isdir(p) else [p])]; n=0
for f in F:
    for l in C.bare_forceinline_lines(open(f,encoding='utf-8',errors='replace').read()): print('BARE',f,l); n+=1
print('bareinline',len(F),'files',n,'bare'); sys.exit(1 if n else 0)
