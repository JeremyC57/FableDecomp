import re
E='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/RUN/e/'
for a in ('0091eb60','0095e260','00979d80'):
    t=open(E+a+'.cpp',newline='').read(); assert '\r' not in t
    m=re.search(r'namespace NCreatureAI ?\n? ?\{\n(?:.*\n)*?    struct CIsRunnableModuleCarrying(?:.*\n)*?    \};\n\}\n',t) if a!='00979d80' else re.search(r'namespace NCreatureAI \{\nstruct __declspec\(novtable\)(?:.*\n)*?struct CIsRunnableModuleCarrying(?:.*\n)*?\};\n\}\n',t)
    t=t[:m.start()]+'#include "engine/NCreatureAI_CIsRunnableModuleBase.h"\n'+t[m.end():]
    if a=='00979d80': o,n='(&GetWorld(), (CThing*)PBrain->Creature).IsRunnable()','(GetWorld(), *PBrain->Creature).IsSatisfied()'
    else: o,n='(&GetWorld(), PBrain->Creature).IsRunnable()','(GetWorld(), *(CThingAICreature*)PBrain->Creature).IsSatisfied()'
    assert t.count(o)==1; t=t.replace(o,n)
    open(E+a+'.cpp','w',newline='').write(t)
