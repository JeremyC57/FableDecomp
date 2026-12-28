import io,contextlib,itertools
with contextlib.redirect_stdout(io.StringIO()): exec(open('s10.py').read().replace('sweep(vs)','pass').split('from show')[0])
R0=L1.replace(O,g('ISNONZERO_ORIGINAL_YXZ')) # default Normalise
hx='#define GFSQR_THERE\n'+L1.replace(O,g('NORMALISE_SQUARE_HELPER','NONZERO_SQUARED_XYZ'))
a0='unsigned long bits=*(unsigned long*)&f;bits&=0x7fffffff;return *(float*)&bits;'; assert a0 in L1
fa=lambda s:s.replace(a0,'*(unsigned long*)&f&=0x7fffffff;return f;')
G='FABLE_RETAIL_GFFASTONEOVERSQRT_'
fo=lambda *n:(lambda s:s.replace(C,''.join('#define %s%s\n'%(G,x) for x in n)+C))
W3='#pragma inline_depth(0)\n        itr++;\n#pragma inline_depth()\n        for (; itr != face_indices.End(); itr++) {\n'; assert W3 in L1
fr=lambda s:s.replace(W3,'#pragma inline_depth(0)\n        for (itr++;\n#pragma inline_depth()\n             itr != face_indices.End(); itr++) {\n')
pb=lambda s:s.replace(C,'#define FABLE_RETAIL_CARRAY_PUSHBACK\n'+C)
I=lambda s:s
FO={'':I,'U':fo('ORIGINAL_UNION'),'US':fo('ORIGINAL_UNION','ORIGINAL_UNION_SQUARE_PAREN_PASS26'),'NG':fo('NEWTON_GROUPED'),'NP':fo('NEWTON_PAREN'),'NS':fo('NEWTON_SQUARE_PAREN'),'NT':fo('NEWTON_STEP_PAREN')}
vs=[]
for (bn,b) in(('nm',L1),('hy',H0)):
  for k,f in FO.items():
    for m in range(8):
      s=f(b)
      if m&1: s=fa(s)
      if m&2: s=fr(s)
      if m&4: s=pb(s)
      vs.append(('%s_%s_%s%s%s'%(bn,k,'A' if m&1 else '','F' if m&2 else '','P' if m&4 else ''),s))
sweep(vs)
