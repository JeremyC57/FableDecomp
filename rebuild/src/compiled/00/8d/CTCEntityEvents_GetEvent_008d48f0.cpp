// CTCEntityEvents::GetEvent(TEvent** out, const TFilter& filter) const [TEvent = NEntityEvents::CEventHitBy, TFilter = CFilter_Bind4<NEntityEvents::CIsHitEventHitByThingWithScriptName, CEventFilter_HitEventWithNoWeapon, NEntityEvents::CIsEventCreatedBeforeOrOn, NEntityEvents::CIsEventCreatedAfter>] -- the newest CEventHitBy event (type 0x1) whose hitting thing has the held script name (0x00811100), with no (live) weapon (0x00810FD0), created on or before the frame, created after the frame
// Leaf: ??$GetEvent@VCEventHitBy@NEntityEvents@@V?$CFilter_Bind4@VCIsHitEventHitByThingWithScriptName@NEntityEvents@@VCEventFilter_HitEventWithNoWeapon@?A0x70a0c557@@VCIsEventCreatedBeforeOrOn@2@VCIsEventCreatedAfter@2@@@@CTCEntityEvents@@QBE_NPAPAVCEventHitBy@NEntityEvents@@ABV?$CFilter_Bind4@VCIsHitEventHitByThingWithScriptName@NEntityEvents@@VCEventFilter_HitEventWithNoWeapon@?A0x70a0c557@@VCIsEventCreatedBeforeOrOn@2@VCIsEventCreatedAfter@2@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D48F0, 186 bytes (+ int3 padding to 192) (`ret 8`, bool in al).
// Name: Ego_r.pdb 0x0090B5F0 + FableWin.pdb 0x02B07160 (this instance of the member template). The `?A0x` part is a hash of the compiled
//   file's path: compare names with it stripped.
// TU: Option S owner of four rows of one retail compiland, game_script_thing.obj (section contributions of Ego_r.pdb and FableWin.pdb):
//   0x008D1130 CGameScriptThing::MsgIsHitByWithWeapon, the only caller (0x008D12F7 calls this row, 0x008D1274 calls 0x008D49B0);
//   0x008D43C0 CEventFilter_HitEventWithWeapon::operator(); this row; 0x008D49B0 the HitEventWithWeapon instance. The other three rows
//   include this file. The filter types are in an anonymous namespace, so home and caller name the same function only in one object.
// Body: engine/CTCEntityEvents.h FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY with GETEVENT_BODY_TYPED (the filter is called on E*:
//   FableWin.pdb ??$?RPAVCEventHitBy@..@?$CFilter_Bind4@..@@QBE_NABQAVCEventHitBy@..@Z 0x02B09970 / 0x02B09A60), as 0x008D47A0 / 0x008D4840.
//   Was a made-up derived class CTCEntityEventsMethods over local event, list and filter models.
// Callees: GetType (vtable slot 1), 0x00811100, 0x00810FD0, the count block DeleteFunc, operator delete 0x00BFE9BC.
// The caller needs the body visible: with GetEvent only declared, &event escapes and the frame differs (DIFFER, 499 v 499 bytes).
// Shape of the caller: component test, then CThing::PeekTC(id, ptr), then the script frames; `NO_WEAPON` picks the NoWeapon filter, else the
//   weapon's global definition index must be above 0. Its callees: GetPItem 0x00A01B50, LowerBound const 0x004365B0, CCharString copy ctor /
//   dtor 0x0099EC30 / 0x0099EAE0, CBasicString<char>::operator== 0x004115A0, CThing::PeekDefinitionManager 0x004C7990,
//   CDefinitionManager::GetDefGlobalIndexFromName 0x009AD410; the quest manager 0x013B89FC.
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
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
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
namespace {
// Local to this source file, as in retail: Ego_r.pdb / FableWin.pdb put both classes in the anonymous namespace of game_script_thing.obj
//   (`?A0x70a0c557`), so no shared header can hold them. NoWeapon is empty; Weapon holds long WeaponDefIndex at +0.
class CEventFilter_HitEventWithNoWeapon {
public:
    bool operator()(NEntityEvents::CEventHitBase* event) const
    {
        CThing* weapon = event->GetPWeaponUsed();
        return weapon == 0 || weapon->IsDead();
    }
};
class CEventFilter_HitEventWithWeapon {
public:
    CEventFilter_HitEventWithWeapon(long weapon_def_index) : WeaponDefIndex(weapon_def_index) { }
    // 0x008D43C0 (thin row). Separate true / false exits, as retail (`mov al,1` / `xor al,al`); `return a && b && c` gives 51 bytes, not 48.
    bool operator()(NEntityEvents::CEventHitBase* event) const
    {
        CThing* weapon = event->GetPWeaponUsed();
        if (weapon && !weapon->IsDead() && weapon->GetDefGlobalIndex() == WeaponDefIndex)
            return true;
        return false;
    }
private:
    long WeaponDefIndex;
};
}

// 0x008D1130 (thin row)
bool CGameScriptThing::MsgIsHitByWithWeapon(const CCharString& attackerScriptName, const CCharString& weaponDefName) const
{
    if (PThing.GetPItem() && !static_cast<CThing*>(PThing.GetPItem())->IsDead()) {
        const CTCEntityEvents* events;
        if (static_cast<const CThing*>(PThing.GetPItem())->PeekTC(TCI_ENTITY_EVENTS, &events)) {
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
                long index = static_cast<CThing*>(PThing.GetPItem())->PeekDefinitionManager().GetDefGlobalIndexFromName(weaponDefName);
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
