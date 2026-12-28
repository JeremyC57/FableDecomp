import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open('s17.py').read().split('\nvs=[')[0])
def m(a,b): assert a in fnA,a; return fnA.replace(a,b,1)
AS=' FABLE_RETAIL_ASSERT(vect_len >= 0.0f);\n'
L0=' if(GFIsNonZero(vect_len)){\n'
LR=' C3DVector result=vect;\n'
LM='  if(result.IsNonZero())'
vs=[]
for k in(1,2,3,4,5): vs.append(('len%d'%k,m(L0,AS*k+L0)))
for k in(1,2,3): vs.append(('in%d'%k,m(L0,L0+AS*k)))
for k in(1,2,3): vs.append(('top%d'%k,m(LR,LR+' FABLE_RETAIL_ASSERT(normal.X <= 1.0f);\n'*k)))
for k in(1,2): vs.append(('mid%d'%k,m(LM,'  FABLE_RETAIL_ASSERT(vect_len > 0.0f);\n'*k+LM)))
vs+=[('neq',m('GFIsNonZero(vect_len)','vect_len>0.0f')),('constdot',m('result-=normal*vect.Dot(normal)','const float dot=vect.Dot(normal);result-=normal*dot')),('ctor',m('result=vect;','result(vect);')),('decl',m(LR+' float vect_len=vect.GetMagnitude();\n',' float vect_len=vect.GetMagnitude();\n'+LR))]
def go(n,f): return both(n,add2(U,f,D3))
with ThreadPoolExecutor(3) as ex:
    for r in ex.map(lambda v:go(*v),vs): print(r[0],*[x for x in r[1:] if ' no ' not in x],sep=' | ')
