from newtext import *
from ed import ed
S0='w/C_ONE_02'
def e(a,*s): ed(S0,a,*s,base='stage')
def h(a,*s): ed(S0,a,*s,base='head')
STR='#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CDEFSTRINGTABLE\n'
e('006f9430',('''  const CEvent* end=i->second.end();
  for(const CEvent* e=i->second.begin();e!=end;++e)''','''  const CEvent* e=i->second.begin();
  const CEvent* end=i->second.end();
  for(;e!=end;++e)'''))
e('006b84e0',('''    position.AreaCenter = C3DVector(0.0f, 0.0f, 0.0f);
    position.BlurCenter = C3DVector(0.0f, 0.0f, 0.0f);
''','''    position.AreaCenter.X = 0.0f;
    position.AreaCenter.Y = 0.0f;
    position.AreaCenter.Z = 0.0f;
    position.BlurCenter.X = 0.0f;
    position.BlurCenter.Y = 0.0f;
    position.BlurCenter.Z = 0.0f;
'''))
e('00675be0',('#define FABLE_RETAIL_CPERS',STR+'#define FABLE_RETAIL_CPERS'))
MM='#define FABLE_RETAIL_CWIDESTRING\n'+STR+'#define FABLE_RETAIL_DEF_CLASS_BASE\n#include "stlport/fable_containers.h"\n'
e('006bd870',('#include "engine/CMusicManager.h"',MM+'#include "engine/CMusicManager.h"'))
e('006bd8a0',('#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS\n',MM.replace('#include "stlport/fable_containers.h"\n','')+'#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS\n#include "stlport/fable_containers.h"\n'))
e('006e8790',('#define FABLE_RETAIL_CINTELLIGENTPOINTER\n','#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_C3DVECTOR\n#define FABLE_RETAIL_C3DVECTOR_PACKED\n'),('#include "engine/CDefending','#include "engine/C3DVector.h"\n#include "engine/CDefending'))
# the component of TCI_ENTITY_EVENTS is CTCEntityEvents
EV='#define FABLE_RETAIL_CTCENTITYEVENTS\n#define FABLE_RETAIL_CTCENTITYEVENTS_HASEVENTOFTYPE\n#include "engine/CTCEntityEvents.h"\n'
for a in ('00664c60','0091e700'):
    h(a,('class CTCBase;\n',''),('enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)\n','#define FABLE_RETAIL_CCHARSTRING\n'+EV))
e('00664c60',('''struct CTCCreatureModeQuery {                   // component kind 0x42
    bool IsInMode(long mode) const;             // 0x00811340
};

''',''),('CTCCreatureModeQuery* modes;\n    if (GetInterface(&modes, 0x42) && modes->IsInMode(13))','CTCEntityEvents* events;\n    if (GetInterface(&events, TCI_ENTITY_EVENTS) && events->HasEventOfType(NEntityEvents::EVENT_KILL_LOCKED))'))
e('0091e700',('''struct CTCModeHolder {                          // interface type 0x42 component
    bool HasMode(unsigned long mode);           // 0x00811340
};

''',''),('CTCModeHolder* pModes;','CTCEntityEvents* events;'),('GetInterface(&pModes, 0x42)','GetInterface(&events, TCI_ENTITY_EVENTS)'),('pModes->HasMode(0x18)','events->HasEventOfType(NEntityEvents::EVENT_CHILD_HURT_GO_TO_MOTHER)'))
h('00938960',('class CTCBase;\n',''),('#include "engine/CVectorMap.h"\n','#include "engine/CVectorMap.h"\n'+EV),('''class CTCCreatureModeManager { public:                 // interface 0x42
    bool HasMode_00811340(long mode) const;                    // 0x00811340 (manifest "CPlayer::HasMode", propagated)
};

''',''),('const CTCCreatureModeManager* modes;','const CTCEntityEvents* events;'),('TCI_ENTITY_EVENTS, &modes','TCI_ENTITY_EVENTS, &events'),('modes->HasMode_00811340(1) || modes->HasMode_00811340(6)','events->HasEventOfType(NEntityEvents::EVENT_HIT_BY) || events->HasEventOfType(NEntityEvents::EVENT_DIED)'))
