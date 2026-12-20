// CGameScriptThing::MsgIsHitBy(const CCharString& attackerScriptName) const -- whether the live thing got a "hit by" entity event (TC 0x42) since the running quest script's last frame: from anyone for an empty name, else from a thing with that script name
// Leaf: ?MsgIsHitBy@CGameScriptThing@@UBE_NABVCCharString@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: 0x013B89FC is the private static CCountedPointer<CQuestManager> CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass,
//   read through the inline static accessor CQuestManager::Get(); the running quest is engine/CQuestManager.h's PQuestCurrentlyRunning
//   (+0x88) through FableWin.pdb ?GetPActiveQuest@CQuestManager@@QBEPAVCActiveQuest@1@XZ (inline in retail), as the landed 0x008D3DD0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D0FB0, length 381 bytes (`ret 4`, bool in al).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, the const component-map LowerBound @ 0x004365B0,
//   CBasicString<char>::operator== @ 0x004115A0 ("" @ 0x0122D70E), CCharString copy ctor/dtor @ 0x0099EC30 / 0x0099EAE0,
//   CTCEntityEvents::GetEvent<CEventHitBy, CFilter_Bind3<CIsEventCreatedAfter, CIsEventCreatedBeforeOrOn,
//   CIsHitEventHitByThingWithScriptName>> @ 0x008D4840 and GetEvent<CEventHitBy, CFilter_Bind2<CIsEventCreatedAfter,
//   CIsEventCreatedBeforeOrOn>> @ 0x008D47A0; the quest manager @ 0x013B89FC (running quest frames).
// Layout: engine/CGameScriptThing.h (PThing +0xC), engine/CSpawnedFuncBase.h; retail CThing UsingComponents +0x20,
//   component map +0x44 (the shared engine/CVectorMap.h, 0x10 bytes), dead +0x91 (the landed MsgIsHitByWithProjectileWeapon 0x008D15B0 model).
// Shape: the empty-name test is fable_string.h's inline CCharString::operator==(const char*) (the null arm's strcmp("", "") as
//   `repe cmpsb`, else the out-of-line CBasicString compare); the script-name filter copies the name into the dead name slot and the
//   GetEvent result is kept in bl across its destructor.
// Link-first (kit LF12_GETEVENT_2): the two event queries call the PDB member template CTCEntityEvents::GetEvent (0x008D4840: Ego_r.pdb
//   0x0090B540 / FableWin.pdb 0x02B06F80; 0x008D47A0: Ego_r.pdb 0x0090B4A0 / FableWin.pdb 0x02B06DA0) with the PDB filter classes of
//   engine/NEntityEvents_EventFilters.h and the shared engine/CFilter_Bind2.h / CFilter_Bind3.h, in place of the made-up
//   CTCEntityEventsNative::GetEvent overloads, their same-TU stand-in bodies and the local filter / Bind / CCharString / pair /
//   quest-manager models. The
//   body is visible (engine/CTCEntityEvents.h FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY, noinline, with the homes' macro block): retail
//   keeps the event out slot unescaped (frame 0x20); with a bodiless declaration VC7.1 lets &event escape (frame 0x24). The pick-any
//   GetEvent copies this unit emits are comdat identical to the homes 0x008D47A0 / 0x008D4840.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY_TYPED
#define FABLE_RETAIL_CEVENTHITBASE_CANONICAL_BASE
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBY_TYPE
#define FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS
#define FABLE_RETAIL_NENTITYEVENTS_SCRIPTNAME_FILTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS_INLINE
#define FABLE_RETAIL_CTHING
// The rest of the unit: the running quest's frames in the 0x008D3DD0 MsgGetThingsKilled form (engine/CQuestManager.h's
//   GetPActiveQuest / CActiveQuest::HasScript / GetScript, CScriptBase::GetPActiveThread and the CSpawnedFuncBase frame accessors).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_SCRIPT
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSCRIPTBASE_GETPACTIVETHREAD_INLINE
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_SCRIPTFRAMES_INLINE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NEntityEvents_CEventHitBy.h"
#include "engine/NEntityEvents_EventFilters.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CFilter_Bind3.h"
#include "engine/CTCEntityEvents.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptThing.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CScriptBase.h"
#include "engine/CQuestManager.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > ComponentMap;
typedef ComponentMap::value_type ComponentEntry;
// The thing: the HEAD row's flat retail-offset view (UsingComponents +0x20, component map +0x44, dead bit +0x91), as the landed
//   0x008D15B0. (CThing::PeekTC<const CTCEntityEvents> gives the same leaf but emits a pick-any PeekTC copy that differs from its
//   landed home 0x005D86E5, so the view stays.)
struct CThingNative {
    void*          VTable;
    unsigned char  Base[0x1c];
    unsigned int   UsingComponents[9];                  // +0x20
    ComponentMap   Components;                          // +0x44
    unsigned char  Metadata[0x3d];
    unsigned char  LifeFlags;                           // +0x91 (bit 0 = dead)
};
struct PointerView {                                    // CIntelligentPointer<CThing>
    void*            VTable;
    void*            Info;
};
typedef CFilter_Bind2<NEntityEvents::CIsEventCreatedAfter, NEntityEvents::CIsEventCreatedBeforeOrOn> CInFramesFilter;
typedef CFilter_Bind3<NEntityEvents::CIsEventCreatedAfter, NEntityEvents::CIsEventCreatedBeforeOrOn, NEntityEvents::CIsHitEventHitByThingWithScriptName> CInFramesByNameFilter;


bool CGameScriptThing::MsgIsHitBy(const CCharString& attackerScriptName) const
{
    const PointerView* p = reinterpret_cast<const PointerView*>(&PThing);
    if (((CThingNative*)((CBaseIntelligentPointer*)p)->GetPItem()) && !(((CThingNative*)((CBaseIntelligentPointer*)p)->GetPItem())->LifeFlags & 1)) {
        CQuestManager::CActiveQuest* quest = CQuestManager::Get().GetPActiveQuest();
        long last = (quest && quest->HasScript()) ? quest->GetScript().GetPActiveThread()->GetLastScriptFrame() : 0;
        long current = (quest && quest->HasScript()) ? quest->GetScript().GetPActiveThread()->GetCurrentScriptFrame() : 0;
        CThingNative* thing = ((CThingNative*)((CBaseIntelligentPointer*)p)->GetPItem());
        if (thing->UsingComponents[2] & 4) {
            const CTCEntityEvents* events;
            {
                const ComponentMap* map = &thing->Components;
                ETCInterfaceType key = (ETCInterfaceType)0x42;
                const ComponentEntry* it = map->LowerBound(key);
                const ComponentEntry* end = map->end();
                events = (const CTCEntityEvents*)((void*)((it == end || it->first > 0x42) ? end : it)->second);
            }
            NEntityEvents::CEventHitBy* event;
            if (attackerScriptName == "") {
                if (events->GetEvent(&event, CInFramesFilter(NEntityEvents::CIsEventCreatedAfter(last), NEntityEvents::CIsEventCreatedBeforeOrOn(current))))
                    return true;
            } else if (events->GetEvent(&event, CInFramesByNameFilter(NEntityEvents::CIsEventCreatedAfter(last),
                    NEntityEvents::CIsEventCreatedBeforeOrOn(current), NEntityEvents::CIsHitEventHitByThingWithScriptName(attackerScriptName))))
                return true;
        }
    }
    return false;
}
