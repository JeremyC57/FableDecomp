import sys,os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)));from cmpo import fns
N='SCRATCH/lanes/CB3/'
bad=0
for r in open(N+'in/C_NCURE_6/rows.txt').read().split():
    a,b=fns(N+'nc6/n_prev/%s.obj'%r),fns(N+'nv/vtp/C_NCURE_6/n/%s.obj'%r)
    if a!=b:bad+=1;print(r,'differs')
print('objects with a changed function',bad)
