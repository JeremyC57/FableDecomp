"""n14.py : 30 Dec, local_models.py: five class models of the C_ONE_02 texts that have a shared header use it"""
from n10h import *
def cut(a,b,e,new):
    t=rd(p(a)); i=t.index(b); e=e.rstrip('\n'); j=t.index(e,i)+len(e); j+=t[j:j+1]=='\n'; assert t.count(b)==1; wr(p(a),t[:i]+new+t[j:])
ed('006f9560',('namespace NAnimationEvents { class CEvent { public: long m_a, m_b; }; }\n','#include "engine/NAnimationEvents_CEvent.h"\n'))
cut('00810f90','class CThing_Retail { public:','return false;\n}\n}\n','''#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/NEntityEvents_CEventHitBase.h"
#define FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS
#include "engine/NEntityEvents_EventFilters.h"

bool NEntityEvents::CIsHitEventHasHitByThing::operator()(const CEventHitBase* event) const
{
    CThing* thing = event->PHitParams->GetPThingHitting();
    if (thing && !thing->IsDead())
        return true;
    return false;
}
''')
cut('00877160','class CGameCameraManager;','m_rateD = 0.01f;\n}\n','''#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_CTOR
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_ROLLING_AVERAGE        // CameraManager is a reference (both PDBs)
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_SCAN_THINGS_PASS30     // ScanThings is a std::vector
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE                  // declared only: its landed home is 0x004DF88A
#include "engine/CIntelligentPointer.h"
#include "engine/NCameraModes_CTools.h"

NCameraModes::CTools::CTools(const CGameCameraManager& camera_manager)
    : CameraManager(camera_manager)
{
    CameraMeshOffsetDistance = 0.12f;
    CameraCreatureOffsetDistance = 0.03f;
    CameraLandscapeOffsetDistance = 0.2f;
    CameraThemeOffsetDistance = 0.01f;
}
''')
cut('008e7e10','class CThing;\n','return count >= required;\n}\n','''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_BRIAR_ROSE
#define FABLE_RETAIL_AI_CREATURE_ONHIT_PASS29          // the declaration of IsAllowedToHitBriarRose
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CBriarRoseDef.h"
#include "engine/NCreatureMode_CModeBriarRoseConcentrate.h"
namespace {
class CIsImposterHit { public:                     // Ego_r.pdb empty functor in an anonymous namespace
    bool operator()(const CIntelligentPointer<CThing>& thing) const;   // 0x008E8A10
};
}
long NCreatureMode::CModeBriarRoseConcentrate::IsAllowedToHitBriarRose() const
{
    long required = 2;
    if (!PDef.IsNull())
        required = PDef->GuranteedImpostersHitBeforeAllowedToHitBriar;
    const CIntelligentPointer<CThing>* last = Imposters.end();
    const CIntelligentPointer<CThing>* it = Imposters.begin();
    CIsImposterHit matcher;
    long count = 0;
    for (; it != last; ++it) {
        if (matcher(*it))
            ++count;
    }
    return count >= required;
}
''')
h=rd('w/C_ONE_02.bk14/src/compiled/'+ent['008d15b0']['Source']); m=[l for l in h.split('\n') if l.startswith('//')]
keep=[l for l in m if l.startswith(('// CGameScriptThing::Msg','// Leaf','// Retail: ','// Flags','// Callees'))]
import subprocess
s=rd(W+'rebuild/src/compiled/00/8d/CTCEntityEvents_GetEvent_008d4b50.cpp'); d=[l.split('  ')[0].rstrip() for l in s.split('\n') if l.startswith('#') and not re.search(r'GETEVENT_BODY|HITFLAGS|HITBYSPECIAL|HITBY_TYPE|FILTERS_INLINE|LIST_REVERSE',l)]
k=[i for i,l in enumerate(d) if l.startswith('#include')][0]; d.insert(k,'#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_GETBUILDUPTIME_ONE')
wr(p('008d15b0'),'\n'.join(keep)+'''
// Text: the shared headers, as in the landed sibling MsgIsHitByWithDecapitate 0x008D1440 of the same file. The event query calls the PDB member template
//   CTCEntityEvents::GetEvent<CEventHitBy, CFilter_Bind4<CIsHitEventHitByShot, CIsHitEventHitByThingWithScriptName, CIsEventCreatedBeforeOrOn,
//   CIsEventCreatedAfter> > (0x008D4CD0), declared by the header.
'''+'\n'.join(d)+'''

bool CGameScriptThing::MsgIsHitByWithProjectileWeapon(const CCharString& script_name, float& buildup_time) const
{
    if (PThing.GetPItem() && !static_cast<CThing*>(PThing.GetPItem())->IsDead()) {
        CQuestManager::CActiveQuest* quest = CQuestManager::Get().GetPActiveQuest();
        long last = (quest && quest->HasScript()) ? quest->GetScript().GetPActiveThread()->GetLastScriptFrame() : 0;
        quest = CQuestManager::Get().GetPActiveQuest();
        long current = (quest && quest->HasScript()) ? quest->GetScript().GetPActiveThread()->GetCurrentScriptFrame() : 0;
        const CTCEntityEvents* events;
        if (static_cast<const CThing*>(PThing.GetPItem())->PeekTC(TCI_ENTITY_EVENTS, &events)) {
            NEntityEvents::CEventHitBy* event;
            if (events->GetEvent(&event, GFFilter_Bind4(NEntityEvents::CIsHitEventHitByShot(), NEntityEvents::CIsHitEventHitByThingWithScriptName(script_name),
                    NEntityEvents::CIsEventCreatedBeforeOrOn(current), NEntityEvents::CIsEventCreatedAfter(last)))) {
                buildup_time = event->GetBuildupTime();
                return true;
            }
        }
    }
    return false;
}
''')
