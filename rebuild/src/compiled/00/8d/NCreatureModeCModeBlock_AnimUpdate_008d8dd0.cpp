// NCreatureMode::CModeBlock::AnimUpdate(CAnimateThing&) -- while the creature does nothing, keeps its main animation on the combat component's blocking animation: unless that one (CREATURE_ANIM_BLOCKING) is still playing, starts it with the blend times of the entry
// Leaf: ?AnimUpdate@CModeBlock@NCreatureMode@@UAEXAAVCAnimateThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D8DD0, 194 bytes and the padding; virtual slot 2 of 0x01267C3C.
// Name: Ego_r.pdb and FableWin.pdb. The statements are those of the debug build (FableWin 0x02843140). The class CModeBlock has no shared header; it is written here as in the row 0x008D8EA0, on the shared CModeBase.
// Every class but the ones named here comes from the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CMODESTRAFE_ANIMUPDATE_PASS32
#define FABLE_RETAIL_CANIMSET_STRAFE_FINISHED_INLINE
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMINIT_CTORS
#define FABLE_RETAIL_CANIMINIT_CTOR_SIZE_BODY
#define FABLE_RETAIL_CANIMATIONENTRY_ACCESSORS
#define FABLE_RETAIL_CANIMATIONENTRY_BLENDTIMES
#define FABLE_RETAIL_ECREATUREANIM_ALL
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CTCCOMBAT_GETBLOCKINGANIMATIONENTRY_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/ECreatureAnim.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCreatureModeManager.h"
namespace NCreatureMode { class CModeStrafe; }   // engine/CAnimSet.h names it as a friend
#include "engine/CAnimInit.h"
#include "engine/CAnimateThing.h"
#include "engine/CAnimationEntry.h"
#include "engine/CTCCombat.h"

namespace NCreatureMode {
struct CModeBlock : CTCCreatureModeManager::CModeBase {   // vtable 0x01267C3C, as the landed row 0x008D8EA0 has it
    CThingCreatureBase* PCreature;                        // +0x1c
    virtual void AnimUpdate(CAnimateThing& anim);         // slot 2
};
}

void NCreatureMode::CModeBlock::AnimUpdate(CAnimateThing& anim)
{
    const CTCCombat* combat;
    if (GetParentThing().PeekTC(TCI_COMBAT, &combat)) {
        if (!PCreature->IsPerformingAnyAction()) {
            if (anim.IsMainAnimFinished() || anim.GetMainAnimType() != CREATURE_ANIM_BLOCKING) {
                const CAnimationEntry& entry = combat->GetBlockingAnimationEntry();
                anim.SetMainAnim(CAnimInit(CREATURE_ANIM_BLOCKING, 0, entry.BankIndex, ANIM_UPDATE_FROM_SPEED, false, entry.GetAnimateThingFlags(), 100),
                    entry.GetTimeToBlendIn(GetParentThing()), entry.GetDelayTime());
            }
        }
    }
}
