import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open('s17.py').read().split('\nvs=[')[0])
b=open('B.cpp').read()
b=b.replace('#ifndef GFSQR_THERE\n','').replace('inline float FABLE_FASTCALL GFSqr(float n){return n*n;}\n#endif\n','inline float FABLE_FASTCALL GFSqr(float n){return n*n;}\n')
one=b.replace('#pragma inline_depth(0)\n        for (itr++;\n#pragma inline_depth()\n             itr','#pragma inline_depth(0)\n        itr++;\n#pragma inline_depth()\n        for (; itr')
assert one!=b
nr=one.replace('#define FABLE_RETAIL_STLP_VECTOR_RESERVE\n','#define FABLE_RETAIL_STLP_VECTOR_RESERVE_DECL_ONLY\n')
A=' '*12+'FABLE_RETAIL_ASSERT(face_index < Faces.size());\n'; A2=' '*8+'FABLE_RETAIL_ASSERT(face_index < Faces.size());\n'
f2=one.replace(A,'',1); f3=one.replace(A2,'',1); i=one.rindex(A); f4=one[:i]+one[i+len(A):]
nov=one.replace('CArray<C3DVector> face_normals','std::vector<C3DVector> face_normals')
vs=[('one',one),('nodecl',nr),('no1st',f2),('no2nd',f3.replace('','') ),('no3rd',f4),('vec',nov)]
with ThreadPoolExecutor(3) as ex:
    for r in ex.map(lambda v:both(*v),vs): print(*r,sep=' | ')
open('B1.cpp','w').write(one)
