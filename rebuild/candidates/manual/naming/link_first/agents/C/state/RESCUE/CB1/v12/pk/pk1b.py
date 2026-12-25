import os,io,contextlib
with contextlib.redirect_stdout(io.StringIO()): exec(open(os.environ['L']+'/v12/pk/reach4.py').read())
ks=open(L+'/v12/C_PKTABLES_1.lst').read().split(); B={'libpk/CAllocateVisitor.h','libpk/CResourceWorldVisitor.h','libpk/CGridCursorVisitors.h'}
for r in ks:
    if r in X and X[r]&B: print(r,sorted(X[r]&B),fn[r].split('/')[-1])
hs=sorted(set().union(*[X[r] for r in ks if r in X and not X[r]&B])&H); print(len(hs),hs)
import sys
sys.argv=['x']; ns={}
with contextlib.redirect_stdout(io.StringIO()): exec(open(L+'/v12/pk/cut3.py').read(),ns)
dr={r for r in ks if r in X and X[r]&B}; g_=[g[0] for g in ns['G'] if g[0]&dr]; print('groups out',g_)
k2=[r for r in ks if not any(r in g for g in g_)]; tb=set().union(*[g[2] for g in ns['G'] if g[1]&set(k2)])
open(L+'/v12/C_PKTABLES_1.lst','w').write('\n'.join(k2)+'\n'); open(L+'/v12/pk/pk1a.hd','w').write('\n'.join(hs)+'\n'); print(len(k2),'rows',len(tb),'tables')
part=[(sorted(g[0]-set(k2)),sorted(g[0]&set(k2))) for g in ns['G'] if g[0]&set(k2) and g[0]-set(k2)]; print('split groups',part)
