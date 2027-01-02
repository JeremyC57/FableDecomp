"""p2.py : probes: n dead expansions before the loop or in front of the function"""
from pr import *
A='    unsigned long layer_count = morph.Blends.size();\n'; G='namespace NEngineInternal { extern CEngineResourceManager'
GL='inline long Id(long x) { long y = x; if (y > 3) y += 5; return y; }\n'
def t(x,n): j=x.index(G); return (x[:j]+GL+x[j:]).replace(A,'    Id(1);\n'*n+A)
for n in (8,16,32,64): print('with n =',n,sib(t(h,n)),flush=True)
a=h.index('    if (it != GeneratedMorphs.end()'); b=h.index('    if (!bank_index) {\n'); q=h[:a]+h[b:]
for n in (4,8,16,32): print('without IsNearlyIdentical, n =',n,sib(t(q,n)),flush=True)
