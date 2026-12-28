import io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open('s10.py').read().replace('sweep(vs)','pass').split('from show')[0])
F={'sc':'#define for if (0); else for\n','br':'#define for if (0) {} else for\n','fl':'#define for if (false) {} else for\n'}
N='namespace QuadricOptimiserInternals {\n'
vs=[]
for nm,b in(('nm',L1),('hy',H0),('un',L1.replace(O,g('NORMALISE_UNPAREN'))),('hx','#define GFSQR_THERE\n'+L1.replace(O,g('NORMALISE_SQUARE_HELPER','NONZERO_SQUARED_XYZ'))),('ba',B)):
  for k,f in F.items(): vs.append((nm+k,b.replace(N,f+N,1)))
sweep(vs)
