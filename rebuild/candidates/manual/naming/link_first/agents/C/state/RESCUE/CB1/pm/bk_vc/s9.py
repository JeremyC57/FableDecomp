import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open('s6.py').read().replace('sweep(vs)','pass'))
MQ='#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF\n'; assert MQ in L1
L2=L1.replace('inline bool FABLE_FASTCALL GFIsNonZero','#ifndef FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF\n#endif\ninline bool FABLE_FASTCALL GFIsNonZero')
vs=[]
for nn,n in(('u',['NORMALISE_UNPAREN']),('l',['NORMALISE_LOCALS']),('lx',['NORMALISE_LOCALS_XYZ']),('ly',['NORMALISE_LOCALS_YZX']),('ac',['NORMALISE_ACCUMULATE_XYZ'])):
  b=L2.replace(O,g(*n))
  for mn,m in(('sq',MQ),('sl',g('MAGNITUDE_SQUARED_LOCAL')),('ns',g('MAGNITUDE_NAMED_SQUARED')),('df',''),('dx',g('SQUAREDMAGNITUDE_XYZ')),('dz',g('SQUAREDMAGNITUDE_ZYX')),('do',g('SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23'))):
    vs.append((nn+'_'+mn,b.replace(MQ,m)))
CM='C3DVector& operator=' 
for k in range(1,13):
    a='#define FABLE_RETAIL_ASSERT_DEAD_ARM\n#include "fable_assert.h"\n'
    b=L2.replace(O,g('NORMALISE_UNPAREN')).replace(C,a+C)
    vs.append(('as%d'%k,b.replace('        itr = face_indices.Begin();\n','        FABLE_RETAIL_ASSERT(Faces.size() > 0);\n'*k+'        itr = face_indices.Begin();\n')))
sweep(vs)
