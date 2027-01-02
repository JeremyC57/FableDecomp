"""p3.py : probes: what kind of thing counts, in the text without the IsNearlyIdentical test (a little below the limit)"""
from pr import *
A='    unsigned long layer_count = morph.Blends.size();\n'; G='namespace NEngineInternal { extern CEngineResourceManager'
a=h.index('    if (it != GeneratedMorphs.end()'); b=h.index('    if (!bank_index) {\n'); q=h[:a]+h[b:]
def t(n,gl,use,x=q): j=x.index(G); return (x[:j]+gl+x[j:]).replace(A,''.join(use.replace('#',str(k)) for k in range(n))+A)
def lim(name,gl,use,hi=64):
    lo=0
    while hi-lo>1:
        m=(lo+hi)//2; r=sib(t(m,gl,use)); print('   ',name,m,r,flush=True)
        if 'RETAIL' in r: lo=m
        else: hi=m
    print(name,': Fable.exe up to',lo,flush=True)
import sys
lim('branch in an inline','inline long Id(long x) { long y = x; if (y > 3) y += 5; return y; }\n','    Id(1);\n',8)
lim('inline without a branch','inline long Ie(long x) { long y = x + 1; return y; }\n','    Ie(1);\n')
lim('local variable','','    long v# = texture_index + #; if (v#) v# = 0;\n')
