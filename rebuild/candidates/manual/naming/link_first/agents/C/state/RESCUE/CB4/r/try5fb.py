import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/tools')
from portlib import *
import re
I=L+'in/C_R3PLAIN_2/src/'; O=L+'in/_try/src/'; D='#define FABLE_RETAIL_'
SH=D+'CCHARSTRING\n'+D+'CCLASS\n'+D+'DEF_CLASS_BASE\n'+D+'CDEFPOINTER_RELEASE_POINTEE\n'+'#include "fable_string.h"\n#include "engine/CDefPointer.h"\nnamespace NUISystem { class CUIMiscThingsDef : public CDefPointeeBase { public:\n    unsigned char _pad08[0xf8 - 0x08];\n    float MapWidth;                                     // +0xF8\n    float MapHeight;                                    // +0xFC\n}; }\nusing NUISystem::CUIMiscThingsDef;\n'
t=open(I+'005fb630.cpp').read()
i=t.index('class CCharString { public:'); j=t.index('class CDefinitionManager {')
t=t[:i]+SH+t[j:]
i=t.index('void* FindDef(long index);'); j=t.index('#include "engine/C3DVector.h"')
t=t[:i]+t[j:]
t=t
open(O+'005fb630.cpp','w').write(t)
t=open(I+'005fb7e0.cpp').read()
i=t.index('void ReleaseDef_s7'); j=t.index('class CDefinitionManager { public:')
t=t[:i]+D+'CWIDESTRING\n'+SH+t[j:]
i=t.index('void* FindDef_s7r_0();'); j=t.index('class CGameDefinitionManager : public')
t=t[:i]+t[j:]
open(O+'005fb7e0.cpp','w').write(t)
