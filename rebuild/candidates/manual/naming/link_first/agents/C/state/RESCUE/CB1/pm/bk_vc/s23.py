import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open('s17.py').read().split('\nvs=[')[0])
def m(a,b): assert a in fnA,a; return fnA.replace(a,b,1)
T='result-=normal*vect.Dot(normal)'; LR=' C3DVector result=vect;\n'
nd=m(LR,''); 
vs=[('expr',m(T,'result-=normal*(vect.X*normal.X+vect.Y*normal.Y+vect.Z*normal.Z)')),
('refv',m(T,'const C3DVector& v=vect;result-=normal*v.Dot(normal)')),('refn',m(T,'const C3DVector& n=normal;result-=normal*vect.Dot(n)')),('refn2',m(T,'const C3DVector& n=normal;result-=n*vect.Dot(n)')),('refn3',m(T,'const C3DVector& n=normal;result-=n*vect.Dot(normal)')),
('reftop',m(LR,LR+' const C3DVector& n=normal;\n').replace('vect.Dot(normal)','vect.Dot(n)')),('refvtop',m(LR,LR+' const C3DVector& v=vect;\n').replace('vect.Dot(normal)','v.Dot(normal)')),
('ptr',m(T,'result-=normal*(&vect)->Dot(normal)')),
('scaled',m(T,'float dot=0.0f;dot=vect.Dot(normal);result-=normal*dot')),
('loc2',m(' float vect_len',' float dot;\n float vect_len').replace(T,'dot=vect.Dot(normal);result-=normal*dot')),
('copyn',m(T,'C3DVector n=normal;result-=n*vect.Dot(n)')),
('xyz1',m(T,'float dot=vect.X*normal.X;dot+=vect.Y*normal.Y+vect.Z*normal.Z;result-=normal*dot'))]
with ThreadPoolExecutor(3) as ex:
    for r in ex.map(lambda v:both(v[0],add2(U,v[1],D3)),vs): print(r[0],*[x for x in r[1:3]],sep=' | ')
