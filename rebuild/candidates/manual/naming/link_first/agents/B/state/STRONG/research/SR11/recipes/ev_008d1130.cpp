// Leaf: ?MsgIsHitByWithWeapon@CGameScriptThing@@UBE_NABVCCharString@@0@Z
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
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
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
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThing.h"
#include "engine/NEntityEvents_CEventHitBy.h"
#include "engine/NEntityEvents_EventFilters.h"
#include "engine/CFilter_Bind4.h"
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
namespace {
// Ego_r.pdb / FableWin.pdb: class CEventFilter_HitEventWithNoWeapon@?A0x70a0c557@@ (empty) and CEventFilter_HitEventWithWeapon (long WeaponDefIndex +0),
// call operators QBE_NPAVCEventHitBase@NEntityEvents@@@Z.
class CEventFilter_HitEventWithNoWeapon {
public:
    bool operator()(NEntityEvents::CEventHitBase* event) const
    {
        CThing* weapon = event->GetPWeaponUsed();
        return weapon == 0 || weapon->IsDead();
    }
};
class CEventFilter_HitEventWithWeapon : public std::unary_function<NEntityEvents::CEventHitBase*, bool> {
public:
    CEventFilter_HitEventWithWeapon(long weapon_def_index) : WeaponDefIndex(weapon_def_index) { }
    bool operator()(NEntityEvents::CEventHitBase* event) const
    {
        CThing* weapon = event->GetPWeaponUsed();
        return weapon && !weapon->IsDead() && weapon->GetDefGlobalIndex() == WeaponDefIndex;
    }
private:
    long WeaponDefIndex;
};
}

bool CGameScriptThing::MsgIsHitByWithWeapon(const CCharString& attackerScriptName, const CCharString& weaponDefName) const
{
    const PointerView* p = reinterpret_cast<const PointerView*>(&PThing);
    if (((CThingNative*)((CBaseIntelligentPointer*)p)->GetPItem()) && !(((CThingNative*)((CBaseIntelligentPointer*)p)->GetPItem())->LifeFlags & 1)) {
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
            CQuestManager::CActiveQuest* quest = CQuestManager::Get().GetPActiveQuest();
            long last = (quest && quest->HasScript()) ? quest->GetScript().GetPActiveThread()->GetLastScriptFrame() : 0;
            quest = CQuestManager::Get().GetPActiveQuest();
            long current = (quest && quest->HasScript()) ? quest->GetScript().GetPActiveThread()->GetCurrentScriptFrame() : 0;
            NEntityEvents::CEventHitBy* event;
            if (weaponDefName == "NO_WEAPON") {
                if (events->GetEvent(&event, GFFilter_Bind4(NEntityEvents::CIsHitEventHitByThingWithScriptName(attackerScriptName),
                        CEventFilter_HitEventWithNoWeapon(), NEntityEvents::CIsEventCreatedBeforeOrOn(current), NEntityEvents::CIsEventCreatedAfter(last))))
                    return true;
            } else {
                long index = ((CThing*)((CBaseIntelligentPointer*)p)->GetPItem())->PeekDefinitionManager().GetDefGlobalIndexFromName(weaponDefName);
                if (index > 0) {
                    if (events->GetEvent(&event, GFFilter_Bind4(NEntityEvents::CIsHitEventHitByThingWithScriptName(attackerScriptName),
                        CEventFilter_HitEventWithWeapon(index), NEntityEvents::CIsEventCreatedBeforeOrOn(current), NEntityEvents::CIsEventCreatedAfter(last))))
                    return true;
                }
            }
        }
    }
    return false;
}
