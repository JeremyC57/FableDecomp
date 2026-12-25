// NCreatureMode::CModeGuildmasterPowerUpHeal::FrameUpdate() -- base update; when the heal timer runs out or the boss has no living helper creatures left, set the "heal followers release" combat action
// Leaf: ?FrameUpdate@CModeGuildmasterPowerUpHeal@NCreatureMode@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) @ 0x008DFFD0, 140 bytes (+ int3 padding), `ret`; vtable 0x012685BC slot 3.
// Callees: CModeBase::FrameUpdate @ 0x0073AC50 (qualified), CVectorMap::LowerBound @ 0x0040F020 (inlined out-parameter
//   GetInterface, type 0xad = bit 13 of the +0x34 dword = CTCBoss), CTCBoss::CountLivingHelpers @ 0x007AEEC0 (landed;
//   manifest "CountEffects" is propagated), CCombatAction_Guildmaster_HealFollowersRelease(CThingCreatureBase*) @ 0x008E4860
//   (the manifest label "...HealFollowersInto" is propagated: the ctor stores vtable 0x012869BC =
//   CCombatAction_Guildmaster_HealFollowersRelease), CThingCreatureBase::SetCurrentAction @ 0x006644F0, ~CCombatActionBase
//   @ 0x0062E900.
// Name: FableWin.pdb `?FrameUpdate@CModeGuildmasterPowerUpHeal@NCreatureMode@@UAEXXZ` (slot 3).
// Layout: Ego_r.pdb CModeGuildmasterPowerUpHeal: CModeStandBase 0x68, Filter +0x68, Timer +0x74.
// Shape: the decremented timer is a named local (kept in ebx across the lookup call); the CTCBoss lookup result is not
//   tested (the absent path joins with the never-written out variable); `||` short-circuits the helper count.
#include "fable_compiler.h"
class CCreatureActionBase;
class CTCBase;

#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThingCreatureBase : public CThing { public:
    bool SetCurrentAction(const CCreatureActionBase& action);   // 0x006644F0
};

class CTCBoss { public:                           // interface type 0xad
    long CountLivingHelpers();   // 0x007AEEC0
};

class CCreatureActionBase { public:               // retail sizeof 0xa8
    virtual void v00();
    unsigned char _body[0xa4];
};
class CCombatActionBase : public CCreatureActionBase { public:   // retail sizeof 0x114
    unsigned char _combat[0x6c];
    virtual ~CCombatActionBase();                  // 0x0062E900
};
class CCombatAction_Guildmaster_HealFollowersRelease : public CCombatActionBase { public:
    CCombatAction_Guildmaster_HealFollowersRelease(CThingCreatureBase& owner);   // 0x008E4860 (Ego_r + FableWin AAV)
};

#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "engine/CTCCreatureModeManager.h"
struct CModeStandBase : CTCCreatureModeManager::CModeBase {        // retail sizeof 0x68
    unsigned char _stand[0x4c];
};

namespace NCreatureMode {
struct CModeGuildmasterPowerUpHeal : CModeStandBase {   // vtable 0x012685BC
    unsigned char Filter[0x0c];            // +0x68 CAnimFilterOfGroup
    long          Timer;                   // +0x74
    virtual void FrameUpdate();
};
}

void NCreatureMode::CModeGuildmasterPowerUpHeal::FrameUpdate()
{
    CTCCreatureModeManager::CModeBase::FrameUpdate();
    long remaining = --Timer;
    CTCBoss* boss;
    ParentThing.GetTC(TCI_BOSS, &boss);
    if (remaining <= 0 || boss->CountLivingHelpers() == 0) {
        CThingCreatureBase* creature = static_cast<CThingCreatureBase*>(&ParentThing);
        creature->SetCurrentAction(CCombatAction_Guildmaster_HealFollowersRelease(*creature));
    }
}
