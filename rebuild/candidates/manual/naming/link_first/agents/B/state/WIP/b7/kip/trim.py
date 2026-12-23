import subprocess,os,glob,re
B='/opt/fable_lane/p9_b7/'; X='/tmp/claude-0/s/122511132393/scratchpad/shd'; env=dict(os.environ,FABLE_ROOT=B+'hw')
def cc(s):
    p=X+'/t.cpp'; o=X+'/t.obj'; open(p,'w').write(s)
    if os.path.exists(o): os.remove(o)
    subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py',p,o],cwd=B+'hw',env=env,capture_output=True); return os.path.exists(o)
for f in sorted(glob.glob(B+'kip/shd/*.cpp')):
    L=open(f).read().split('\n'); k=0
    while k<len(L):
        if L[k].startswith('#') and 'INTELLIGENTPOINTER' not in L[k] and cc('\n'.join(L[:k]+L[k+1:])): del L[k]; continue
        k+=1
    open(f,'w').write('\n'.join(L)); print(os.path.basename(f),[l.split()[1] for l in L if l.startswith('#')])
