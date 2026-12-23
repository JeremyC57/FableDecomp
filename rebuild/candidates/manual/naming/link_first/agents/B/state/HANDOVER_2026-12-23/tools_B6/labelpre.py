"""labelpre.py kNN : (env3) purity of every thin/src row by crawl/purity.py, as the gate's step 4 reads it (NOT_GENUINE when an asm or library row lost its proof line)"""
import sys,os,glob,re
W=os.environ['W']; K='LANEROOT/p9_b6/'+sys.argv[1]; n=0; T=('Retail-asm','Toolchain-library','Retail-volatile')
for f in sorted(glob.glob(K+'/thin/*.cpp')+glob.glob(K+'/src/*.cpp')):
    a=os.path.basename(f)[:8]; h=glob.glob(f'{K}/un/head_{a}.cpp') or glob.glob(f'{K}/src0/{a}.cpp') or glob.glob(f'{W}/rebuild/src/compiled/*/*/*_{a}.cpp')
    x,y=open(h[0],errors='replace').read(),open(f).read()
    for m in T:
        if re.search(r'^// %s:'%m,x,re.M) and not re.search(r'^// %s:'%m,y,re.M): print('STOP',a,'lost its line //',m); n+=1
print('labelpre:',sys.argv[1],n,'STOP'); sys.exit(1 if n else 0)
