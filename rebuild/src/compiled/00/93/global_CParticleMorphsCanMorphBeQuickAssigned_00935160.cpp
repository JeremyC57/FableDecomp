// CAIStateGroup_ScriptingBase<CAIStateGroupBase>::CanFire() -- may the scripted action fire now: the frame has reached NextFrameFireable, the creature's
//   CTCAIScratchpad has a scripting state group (and an action frequency unless this is the first firing), the hero is within MaxHeroReactionDistance
//   (-1 = any distance), and the creature's CTCPerceiveThing directly perceives the hero and is aware of it
// Flags: /O2 /Oy /W3
// Leaf: ?CanFire@?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00935160, 327 bytes, protected thiscall, no parameters.
// Identity (agent BEH63, the PerformAction unit; re-port, BEH62 census): Ego_r.pdb + FableWin.pdb ?CanFire@?$CAIStateGroup_ScriptingBase@VCAIStateGroupBase@@@@IAE_NXZ.
//   CAIStateGroup_PerformAction::IsRunnable 0x009352B0 (vftable 0x0128B398 slot 11) tail-jumps here; the body reads NextFrameFireable (+0x14, the
//   member the landed Fired 0x009350C0 writes) and the CTCAIScratchpad members ActionFrequency (+0x40), ScriptingStateGroup (+0x38) and
//   MaxHeroReactionDistance (+0x3C) (Ego_r layout; FableWin getters ?GetActionFrequency / ?GetScriptingStateGroup / ?GetMaxHeroReactionDistance
//   @CTCAIScratchpad, inline in retail). Was ?Check@Condition@NCondition00935160@@QAE_NXZ on row-local structs (catalog label
//   CParticleMorphs_CanMorphBeQuickAssigned, a propagation). Model: the Fired form (GetCreature().GetTC(&scratchpad)) on the shared template header,
//   add-only opt-in FABLE_RETAIL_CAISTATEGROUP_SCRIPTINGBASE_UNIT.
// Callees: CWorld::GetFrame 0x0049D870, CThing::Components LowerBound 0x0040F020 (GetTC<CTCAIScratchpad>) / const 0x004365B0 (PeekTC, TCI_PERCEIVE_THING),
//   CAIStateGroupBase::PeekPlayerManager 0x008FCF80, CPlayerManager::GetMainPlayer const 0x00449960, CPlayer::PeekPControlledCreature 0x00487DD0,
//   CThing::GetPos 0x004C73D0 (was bound here as the made-up ?GetPosition@CThing@NCondition00935160@@..), CTCPerceiveThing::GetPerceivedThing 0x007446A0 /
//   IsAwareOfThing 0x00643B3B / IsAwarenessOfThingDirect 0x00744430.
// Shape: the PeekTC lookup sits inside the && chain of the final test; written as an early `if (!PeekTC) return false;` VC7.1 swaps ebx / ebp
//   (this / NextFrameFireable-then-hero) through the whole body (same length).
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_CAISTATEGROUP_SCRIPTINGBASE_UNIT
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS_CALLS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CPlayerManager.h"
#include "engine/CAIStateGroup_ScriptingBase.h"
#include <math.h>
#pragma intrinsic(sqrt)
#define FABLE_RETAIL_PLAYER
#include "engine/CPlayer.h"                     // 0x00487DD0 ?PeekPControlledCreature@CPlayer@@QBEPBVCThingPlayerCreature@@XZ
template<> bool CAIStateGroup_ScriptingBase<CAIStateGroupBase>::CanFire()
{
    if (CWorld::GetFrame() < NextFrameFireable)
        return false;
    CTCAIScratchpad* ai_scratchpad;
    GetCreature().GetTC(&ai_scratchpad);
    if (ai_scratchpad->ActionFrequency == -1 && NextFrameFireable != 0)
        return false;
    if (!ai_scratchpad->ScriptingStateGroup)
        return false;
    const CThing* hero = (const CThing*)PeekPlayerManager().GetMainPlayer().PeekPControlledCreature();
    if (!hero)
        return false;
    if (ai_scratchpad->MaxHeroReactionDistance != -1.0f) {
        const C3DVector& a = GetCreature().GetPos();
        const C3DVector& b = hero->GetPos();
        float x = b.X - a.X, y = b.Y - a.Y, z = b.Z - a.Z;
        if (sqrt(z * z + y * y + x * x) > ai_scratchpad->MaxHeroReactionDistance)
            return false;
    }
    const CTCPerceiveThing* perceive;
    if (GetCreature().PeekTC(TCI_PERCEIVE_THING, &perceive) && perceive->GetPerceivedThing() == hero && perceive->IsAwareOfThing() &&
        perceive->IsAwarenessOfThingDirect())
        return true;
    return false;
}
