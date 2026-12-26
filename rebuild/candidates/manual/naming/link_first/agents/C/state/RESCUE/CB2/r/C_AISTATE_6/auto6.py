import re,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_AISTATE_6/'
from gen6b import B
out=[]
for l in open(R+'beh.tsv'):
    c,a=l.split(); b=open(R+'b/%s.cpp'%a).read(); rem=open(R+'b/%s.rem'%a).read()
    rn=[x for x in re.findall(r'(?m)^(\w+):$',rem) if x not in('public','protected','private')]
    if rn!=['CAIStateGroup_'+c] or 'engine/CAIStateGroupBase.h"' not in b+rem and 'CAIStateGroup_FlyingThingBase.h"' not in b: continue
    if '_HeaderLayout' in b: continue
    if a in('0090107a',): pass
    t=open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read()
    n='CAIStateGroup_'+c
    # last include or define line before the function
    L_=b.split('\n'); k=max(i for i,x in enumerate(L_) if x.startswith('#include'))
    h=open(R+'inc/engine/%s.h'%n).read(); need=[]
    if 'CIntelligentPointer<' in h: need.append('CINTELLIGENTPOINTER')
    if 'C3DVector ' in h: need.append('C3DVECTOR')
    need+=['CAISTATEGROUPBASE','CAISTATEGROUPBASE_MEMBERS']+['CAISTATEGROUP_'+x for x in B.get(c,[])]
    have=set(re.findall(r'#define FABLE_RETAIL_(\w+)',b)); add=['#define FABLE_RETAIL_'+x for x in need if x not in have]
    f=min(i for i,x in enumerate(L_) if x.startswith('#include') or x.startswith('#define'))
    L2=L_[:f]+add+L_[f:k+1]+['#include "engine/%s.h"'%n]+L_[k+1:]
    s='\n'.join(L2); s=re.sub(r'\n{3,}','\n\n',s)
    open(R+'e/%s.cpp'%a,'w').write(s); out.append(a)
print(len(out),out)
