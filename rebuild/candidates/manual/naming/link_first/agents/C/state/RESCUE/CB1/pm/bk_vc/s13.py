import io,contextlib,itertools
with contextlib.redirect_stdout(io.StringIO()): exec(open('s12.py').read().split('vs=[]')[0])
IA='#define FABLE_RETAIL_CARRAY_INDEX_ASSERT\n#define FABLE_RETAIL_ASSERT_DEAD_ARM\n'
ix=lambda s:s.replace('#define FABLE_RETAIL_CARRAY_ORIGINAL_AT_VECTOR_INDEX_PASS22\n',IA).replace('Faces.At(face_index)','Faces[face_index]')
vs=[]
for (bn,b) in(('nm',L1),('hy',H0),('hx',hx)):
  for k in('','U','US'):
    for m in range(8):
      s=ix(FO[k](b))
      if m&1: s=fa(s)
      if m&2: s=fr(s)
      if m&4: s=s.replace(GFNP,GFN2)if 0 else pb(s)
      vs.append(('%s_%s_%s%s%s'%(bn,k,'A' if m&1 else '','F' if m&2 else '','P' if m&4 else ''),s))
sweep(vs)
