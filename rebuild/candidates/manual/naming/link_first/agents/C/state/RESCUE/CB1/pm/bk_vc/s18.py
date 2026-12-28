import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open('s17.py').read().split('\nvs=[')[0])
P='FABLE_RETAIL_C3DVECTOR_'
vs=[(d,add2(U,fnA,D3+[P+d])) for d in('DOT_ORIGINAL_SCOPE_PASS23','DOT_XY_THEN_Z','DOT_GROUPED','DOT_ORDERED_YXZ','DOT_ORDERED_ZYX')]
def f(x): return fnA.replace('result-=normal*'+dot,x)
vs+=[('rev',add2(U,f('result-=normal*normal.Dot(vect)'),D3)),('loc',add2(U,f('float d='+dot+';\n  result-=normal*d'),D3)),('sub',add2(U,f('result=vect-normal*'+dot),D3)),('sublate',add2(U,f('result=result-normal*'+dot),D3)),('sub2',add2(U,f('C3DVector offset=normal*'+dot+';result-=offset'),D3)),('resdot',add2(U,f('result-=normal*result.Dot(normal)'),D3))]
with ThreadPoolExecutor(3) as ex:
    for r in ex.map(lambda v:both(*v),vs): print(r[0],*[x for x in r[1:] if ' no ' not in x],sep=' | ')
