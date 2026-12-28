import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open('s16.py').read().split('\nvs=[')[0])
D3=[d for d in D4 if 'DOT' not in d]
fnA=re.sub(r'(\n +)([^\n]*Faces\[face_index\])',r'\1FABLE_RETAIL_ASSERT(face_index < Faces.size());\1\2',fn); print(fnA.count('RETAIL_ASSERT'))
def add2(s,f,ds,pos='back'):
    s=dd(s,ds+['FABLE_RETAIL_QUADRIC_CINDEXLIST_SIZE']).replace(N,hl+N,1); q=s.rindex('}') if pos=='back' else s.index('namespace {\n'); return s[:q]+f+s[q:]
dot='vect.Dot(normal)'
fnB=fnA.replace('result-=normal*'+dot,'float dot=vect.X*normal.X;dot+=vect.Y*normal.Y;dot+=vect.Z*normal.Z;result-=normal*dot')
vs=[('A_nodot',add2(U,fnA,D3)),('A_front',add2(U,fnA,D3,'f')),('A_dot',add2(U,fnA,D4)),('noassert_nodot',add2(U,fn,D3)),('B',add2(U,fnB,D3))]
if __name__=='__main__':
  with ThreadPoolExecutor(3) as ex:
    for r in ex.map(lambda v:both(*v),vs): print(r[0],*[x for x in r[1:] if ' no ' not in x],sep=' | ')
