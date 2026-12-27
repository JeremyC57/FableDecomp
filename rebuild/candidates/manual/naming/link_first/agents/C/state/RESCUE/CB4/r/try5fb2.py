import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/tools')
from portlib import *
I=L+'in/C_R3PLAIN_2/src/'; O=L+'in/_try/src/'; D='#define FABLE_RETAIL_'
SW='DEF_CLASS_BASE CDEFPOINTER_RELEASE_POINTEE CCHARSTRING CWIDESTRING CCLASS CTCBASE CTHING CINTELLIGENTPOINTER CDEFINITIONMANAGER CGAMEDEFINITIONMANAGER CRESOURCELIST CDEFSTRINGTABLE CTCINVENTORYBASE CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY CDEFPOINTER_SETDYNAMICCAST_REREAD CDEFINITIONMANAGER_GETDEF_CUIMISCTHINGSDEF_SIZE_BODY'.split()
SH=''.join(D+x+'\n' for x in SW)+'#include "stlport/fable_containers.h"\n#include "fable_string.h"\n#include "engine/CDefPointer.h"\n#include "engine/CGameDefinitionManager.h"\n#include "engine/NUISystem_CUIMiscThingsDef.h"\nusing NUISystem::CUIMiscThingsDef;\n'
t=open(I+'005fb630.cpp').read()
i=t.index('class CCharString { public:'); j=t.index('#include "engine/C3DVector.h"')
t=t[:i]+SH+t[j:]
t=t.replace('def->MapWidth','def->WorldMapWidth').replace('def->MapHeight','def->WorldMapHeight').replace('class C2DVector { public: float X, Y; };\n','')
open(O+'005fb630.cpp','w').write(t)
t=open(I+'005fb7e0.cpp').read()
i=t.index('void ReleaseDef_s7'); j=t.index('#include "engine/CCountedPointer.h"')
open(O+'005fb7e0.cpp','w').write(t[:i]+SH+t[j:])
