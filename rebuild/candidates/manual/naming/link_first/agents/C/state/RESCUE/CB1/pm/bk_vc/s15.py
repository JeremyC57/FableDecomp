import io,contextlib,itertools
with contextlib.redirect_stdout(io.StringIO()): exec(open('s13.py').read().split('\nvs=[]')[0])
cut=lambda s:s[:s.index('C3DVector COptimisedPrimitive::GetFaceNormal')]+s[s.index('C3DVector COptimisedPrimitive::MakeOrthogonal'):]
Lc=B.replace('std::set<unsigned long>& face_indices = vertex.FaceList.Indices','const CIndexList& face_indices = vertex.FaceList') # no header change: Indices members
Lc=Lc.replace('face_indices.size()','face_indices.Indices.size()').replace('face_indices.begin()','face_indices.Indices.begin()').replace('face_indices.end()','face_indices.Indices.end()')
fr2=lambda s:s.replace('#pragma inline_depth(0)\n        itr++;\n#pragma inline_depth()\n        for (; itr != ','#pragma inline_depth(0)\n        for (itr++;\n#pragma inline_depth()\n             itr != ')
def mk(b,*n):
    s=at(b).replace(O,g(*n)); return ('#define GFSQR_THERE\n' if 'NORMALISE_SQUARE_HELPER' in n else '')+cut(ix(fa(fr2(s))))
nx=lambda s:s.replace('#pragma inline_depth(0)\n','').replace('#pragma inline_depth()\n','')
no=lambda s:''.join(l for l in s.splitlines(True) if 'SUBTRACT_NAMED_RESULT' not in l and 'CROSS_XZ_GROUP' not in l)
vs=[]
for bn,b in(('lst',lst(B)),('ind',Lc),('set',B)):
    vs+=[(bn+'_hy',mk(b,'NORMALISE_SQUARE_HELPER','ISNONZERO_ORIGINAL_YXZ')),(bn+'_nm',mk(b,'NORMALISE_NAMED_SQUARED'))]
vs+=[('no_'+n,no(s)) for n,s in vs]+[('nopragma_'+n,nx(s)) for n,s in vs[:2]]
sweep(vs)
open('best.cpp','w').write(dict(vs)['no_lst_hy'])
