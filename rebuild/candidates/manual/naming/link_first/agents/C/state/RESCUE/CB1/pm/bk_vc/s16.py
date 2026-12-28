import io,contextlib,itertools
with contextlib.redirect_stdout(io.StringIO()): exec(open('s15.py').read().split('\nvs=[]')[0])
from show import show

exec(open('s14.py').read().split('\nif __name__')[0])
S8=ix(fa(fr2(at(lst(B)).replace(O,g('NORMALISE_NAMED_SQUARED')))))
fn=S8[S8.index('C3DVector COptimisedPrimitive::MakeOrthogonal'):S8.rindex('}')]
hl=S8[S8.index('inline float FABLE_FASTCALL GFFloatAbs'):S8.index('namespace QuadricOptimiserInternals {')]
N='namespace QuadricOptimiserInternals {\n'
def dd(s,names): return s.replace(C,''.join('#define '+x+'\n' for x in names if '#define '+x+'\n' not in s)+C,1)
C='#include <new>\n'
D4=['FABLE_RETAIL_STLP_VECTOR_RESERVE','FABLE_RETAIL_STLP_TREE_POSTINC','FABLE_RETAIL_C3DVECTOR_SUBTRACT_ASSIGN','FABLE_RETAIL_C3DVECTOR_DOT_ORDERED_XYZ']
def add(s,front):
    s=dd(s,D4+['FABLE_RETAIL_QUADRIC_CINDEXLIST_SIZE']).replace(N,hl+N,1); 
    if front: q=s.index('namespace {\n')
    else: q=s.rindex('}')
    return s[:q]+fn+s[q:]
vs=[('U_'+d[13:],dd(U,[d])) for d in D4]+[('front',add(U,1)),('back',add(U,0)),('back_ia',add(ia(U),0))]
with ThreadPoolExecutor(3) as ex:
    for r in ex.map(lambda v:both(*v),vs): print(r[0],*[x for x in r[1:] if ' no ' not in x],sep=' | ')
