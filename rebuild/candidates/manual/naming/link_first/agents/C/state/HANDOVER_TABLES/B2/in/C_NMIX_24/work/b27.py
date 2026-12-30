exec(open('SCRATCH/lanes/CD2/x24/b26.py').read().split("C='#define")[0])
D='#define FABLE_RETAIL_CAISTATEGROUPBASE\n'; N='#define FABLE_RETAIL_CAISTATEGROUP_STEALTHSEEKENEMY_%s\n'; N=''.join(N%x for x in('VIRTUAL_MODEL','IMPLICIT_CTOR','SEEK')); I='#include "engine/CAIStateGroupBase.h"\n'
for r in('0093c4e0','0093c6d0','0093c7b0'):
    cut(r,'class CAIStateGroup_StealthSeekEnemy : public','%s CAIStateGroup_StealthSeekEnemy::'%('bool' if r[-4:]=='c4e0' else 'void')); rep(r,(D,D+N))
    t=rd(r); t=re.sub(r'(// Classes: the shared headers); the state group is written here[^\n]*',r'\1.',t); i=t.rindex('#include "'); j=t.index('\n',i)+1; t=t[:j]+'#include "engine/CAIStateGroup_StealthSeekEnemy.h"\n'+t[j:]; wr(r,t)
# 0088bcb0
r='0088bcb0'; a=rd(r).index('class CThingAICreature { public:'); b=rd(r).index('bool CAIBrain::Update('); print(rd(r)[rd(r).index('#define'):a])
