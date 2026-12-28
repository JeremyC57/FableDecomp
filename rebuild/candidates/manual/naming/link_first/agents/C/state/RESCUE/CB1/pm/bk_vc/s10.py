import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open('s6.py').read().replace('sweep(vs)','pass'))
H0='#define GFSQR_THERE\n'+L1.replace(O,g('NORMALISE_SQUARE_HELPER','ISNONZERO_ORIGINAL_YXZ')); vs=[('hy',H0)]
A='#define FABLE_RETAIL_ASSERT_DEAD_ARM\n#include "fable_assert.h"\n'
for k in range(1,14): vs.append(('hy_as%d'%k,H0.replace(C,A+C).replace('        itr = face_indices.Begin();\n','        FABLE_RETAIL_ASSERT(Faces.size() > 0);\n'*k+'        itr = face_indices.Begin();\n')))
for k in range(1,14): vs.append(('nm_as%d'%k,L1.replace(C,A+C).replace('        itr = face_indices.Begin();\n','        FABLE_RETAIL_ASSERT(Faces.size() > 0);\n'*k+'        itr = face_indices.Begin();\n')))
sweep(vs)
from show import show
show(H0,(0,))
