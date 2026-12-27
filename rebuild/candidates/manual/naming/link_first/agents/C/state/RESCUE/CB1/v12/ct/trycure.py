# trycure.py: variants of keeping both copies (CDefPointer members for size, deleting destructor of CIntelligentPointer<CThing> for speed); writes try/src
import re
D='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/v12/ct/'
E='#pragma optimize("", on)'
for a,d in (('004defa7','CKrakenDef'),('004e2250','CTargetingDef')):
    t=open(D+'keep1/%s.cpp'%a).read(); t=t.rstrip('\n')+'\n'
    X='CDefPointer<const %s>'%d
    v={'1':t+'template void %s::Release();\ntemplate %s::~CDefPointer();\n%s\n'%(X,X,E),
       '2':t+E+'\ntemplate class CIntelligentPointer<CThing>;\n#pragma optimize("s", on)\n',
       '3':t.replace('#include "engine/CTCKraken.h"\n','#include "engine/CDefPointer.h"\nclass CKrakenDef;\n#pragma optimize("s", on)\ntemplate<> FABLE_FORCEINLINE void CDefPointer<const CKrakenDef>::Release() { if (Object) { CDefPointeeBase* object = Object; if (--object->IVRefCount == 0) object->Delete(); Object = 0; } }\ntemplate<> FABLE_FORCEINLINE CDefPointer<const CKrakenDef>::~CDefPointer() { Release(); }\n#pragma optimize("", on)\n#include "engine/CTCKraken.h"\n')
            .replace('#include "engine/CTCTargetingPlayer.h"\n','#include "engine/CDefPointer.h"\nclass CTargetingDef;\ntemplate<> FABLE_FORCEINLINE void CDefPointer<const CTargetingDef>::Release() { if (Object) { CDefPointeeBase* object = Object; if (--object->IVRefCount == 0) object->Delete(); Object = 0; } }\ntemplate<> FABLE_FORCEINLINE CDefPointer<const CTargetingDef>::~CDefPointer() { Release(); }\n#include "engine/CTCTargetingPlayer.h"\n')+E+'\n',}
    for k in v: open('src/%s_%s.cpp'%(a,k),'w').write(v[k])
