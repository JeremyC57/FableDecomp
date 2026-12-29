// CAIStateGroup_ScorpionKing::Cleanup() -- leave the combat manager if the creature is a combatant; unless the
// Leaf: ?Cleanup@CAIStateGroup_ScorpionKing@@UAEXXZ
// creature is alive with at least 1.0 health, reset every live trap thing that has the trap interface (0x7D).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0097B780, length 236 bytes (+ int3 padding).
// Callees: CThingCreatureBase::IsInMeleeAsAttacker @ 0x00662410, CAIStateGroupBase::GetWorld @ 0x008FCFC0 (+0x4c = CCombatManager), CCombatManager::DeregisterCombatant
// @ 0x006ED9C0, CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (IS_THING_ALIVE, then the thing), CVectorMap::LowerBound
// @ 0x0040F020 (inlined HasTC + entry lookup, type 0x7D, bit 29 of the dword at +0x2c), CTCTrapBase::ManualActivate
// @ 0x00787C07; 1.0f @ 0x0122DED8.
// Shape: `for (unsigned long i = 0; i < TrapThings.size(); ++i)` over the vector<CIntelligentPointer<CThing>> at +0x1c
// (size re-read every pass, `sar 3`, unsigned `jb`), the element reloaded through the begin pointer each time.
// Class: engine/CAIStateGroup_ScorpionKing.h (PArenaCentre +0x14, TrapThings +0x1c).
// Shape: the combat manager is reached in the call expression (`GetWorld().GetCombatManager().DeregisterCombatant(...)`,
//   retail `mov ecx,[eax+4Ch]`), and the trap vector's
//   operator[] is STLport's `*(begin() + i)` (retail `mov eax,[edi+1Ch] ; lea ecx,[eax+ebp]`; `First[i]` folds to add).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_SCORPIONKING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_COMBATMANAGER
#define FABLE_RETAIL_CCOMBATMANAGER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCTRAPBASE
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_ScorpionKing.h"
#include "engine/CAIBrain.h"
#include "engine/CCombatManager.h"
#include "engine/CTCTrapBase.h"
#include "engine/CWorld.h"
#include "engine/ThingAlive.h"

void CAIStateGroup_ScorpionKing::Cleanup()
{
    if (GetCreature().IsInMeleeAsAttacker())
        GetWorld().GetCombatManager().DeregisterCombatant(GetCreature());
    if (IS_THING_ALIVE(&GetCreature()) && !(GetCreature().GetHealth() < 1.0f))
        return;
    for (unsigned long i = 0; i < TrapThings.size(); ++i) {
        if (IS_THING_ALIVE(TrapThings[i])) {
            CThing* trap = TrapThings[i].Get();
            if (trap->HasTC(TCI_TRAP))
                ((CTCTrapBase&)trap->GetTC(TCI_TRAP)).ManualActivate();
        }
    }
}
