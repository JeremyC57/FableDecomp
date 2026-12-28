import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open('s17.py').read().split('\nvs=[')[0])
i=U.index('C3DVector COptimisedPrimitive::GetFaceNormal'); j=U.index('\n}\n',i)+3
print(U[i-200:j+300])
gf=U[i:j]
V=U[:i]+U[j:]
def try3(b,*n):
    s=ix(fa(fr2(at(lst(b)).replace(O,g(*n))))); return ('#define GFSQR_THERE\n' if 'NORMALISE_SQUARE_HELPER' in n else '')+s
vs=[('U_nogfn',V),('own_nm',try3(B,'NORMALISE_NAMED_SQUARED')),('own_hy',try3(B,'NORMALISE_SQUARE_HELPER','ISNONZERO_ORIGINAL_YXZ'))]
with ThreadPoolExecutor(3) as ex:
    for r in ex.map(lambda v:both(*v),vs): print(r[0],*[x for x in r[1:] if ' no ' not in x],sep=' | ')
open('own_nm.cpp','w').write(vs[1][1]);open('own_hy.cpp','w').write(vs[2][1])
