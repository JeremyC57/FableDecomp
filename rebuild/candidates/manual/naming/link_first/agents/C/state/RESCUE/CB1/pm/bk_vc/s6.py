from sw import *
exec(open('s5.py').read().split("vs+=[('lst'")[0].split('\n',1)[1])
P='FABLE_RETAIL_C3DVECTOR_'; O='#define FABLE_RETAIL_C3DVECTOR_NORMALISE_NAMED_SQUARED\n'; assert O in B
g=lambda *x:''.join('#define %s%s\n'%(P,y) for y in x)
NM={'h':['NORMALISE_SQUARE_HELPER'],'hg':['NORMALISE_SQUARE_HELPER','NORMALISE_GROUPED_SUM'],'hG':['NORMALISE_SQUARE_HELPER','SQUARE_GROUPED_PASS23'],'hGg':['NORMALISE_SQUARE_HELPER','SQUARE_GROUPED_PASS23','NORMALISE_GROUPED_SUM'],'d':[],'dx':['SQUAREDMAGNITUDE_XYZ'],'dz':['SQUAREDMAGNITUDE_ZYX'],'do':['SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23'],'pz':['NORMALISE_PAREN_SQUARES_ZYX'],'px':['NORMALISE_PAREN_SQUARES_XYZ'],'yzx':['NORMALISE_YZX_LOCALS'],'l':['NORMALISE_LOCALS']}
NZ={'yxz':['ISNONZERO_ORIGINAL_YXZ'],'xyz':['NONZERO_SQUARED_XYZ'],'zyx':['ISNONZERO_ZYX'],'yzb':['ISNONZERO_YZX_BRACKET'],'def':[]}
L1=at(lst(B))
for a in NM:
  for z in NZ:
    s=L1.replace(O,g(*NM[a],*NZ[z]))
    if a[0]=='h': s='#define GFSQR_THERE\n'+s
    vs.append((a+'_'+z,s))
sweep(vs)
