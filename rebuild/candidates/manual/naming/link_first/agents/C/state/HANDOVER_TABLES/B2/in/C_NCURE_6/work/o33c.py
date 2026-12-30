import sys,glob,os
sys.path.insert(0,'SCRATCH/lanes/CB3/nc6/ai'); import cmpo,re
N='SCRATCH/lanes/CB3/nc6/';Y='??$GetTC@VCTCVillageMember@@@CThing@@QAE_NPAPAVCTCVillageMember@@@Z'
H=cmpo.fns('SCRATCH/lanes/CB3/nv/vtp/C_NCURE_6/n/00660dd8.obj')[Y]
for o in sorted(glob.glob(N+'o33so/*.obj')):
    a=os.path.basename(o)[:8];A=cmpo.fns(N+'o33/%s.obj'%a);B=cmpo.fns(o);m=re.search(r'^// Leaf:\s*(\S+)',open(N+'o33s/x_%s.cpp'%a,encoding='latin1').read(),re.M);n=cmpo.nn(m[1]) if m else None
    print(a,'copy',len(B[Y][0]) if Y in B else '-', 'EQUAL to home' if B.get(Y)==H else 'differs','| own',('same' if A.get(n)==B.get(n) and n in A else 'CHANGED or no leaf'),'| other functions changed',sum(1 for x in A if A[x]!=B.get(x) and x!=Y))
