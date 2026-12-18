// NCreatureMode::CModeSummonerLightningOrb::OnDeactivate() -- the CModeStandBase deactivation, then (live parent) resume a player's animation and remove the parent's 0xee component, then kill the live charge effects behind +0x84 and +0x7c
// Leaf: ?OnDeactivate@CModeSummonerLightningOrb@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D79F0, 151 bytes (`ret`).
// Callees: CModeStandBase::OnDeactivate @ 0x00861D00, CThingAICreature::SuspendAI @ 0x00833A10,
// CThing::RemoveTC(long) @ 0x004C9840 (GOTCHAS chunk 140 label), CBaseIntelligentPointer::GetPItem @ 0x00A01B50,
// CThing::Kill(bool) @ 0x004C9B80.
// Layout: Ego_r.pdb CModeSummonerLightningOrb: Filter +0x68, PTarget +0x74, PChargeEffect +0x7c, POrbChargeEffect +0x84,
// Timer +0x8c.
// Shape: the constant 1 lives in ebx (bit tests, the type compare and the Kill argument share it).
// Naming (PLAN7 Q2 class:CThing): ported onto the shared headers (engine/NCreatureMode_CModeSummonerLightningOrb.h, CModeStandBase.h,
//   CThing.h, CThingAICreature.h), replacing the local NCreatureMode::CThing / CThingTC models: the callees are now
//   ?RemoveTC@CThing@@QAEXW4ETCInterfaceType@@@Z (0x004C9840, TCI_ELECTROCUTE_ON_TOUCH = 238 = 0xEE) and ?Kill@CThing@@QAEX_N@Z
//   (0x004C9B80), both Ego_r + FableWin.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED   // SuspendAI(bool, void*) declaration (Ego_r + FableWin ?SuspendAI@CThingAICreature@@QAEX_NPAX@Z)
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/ThingAlive.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/NCreatureMode_CModeSummonerLightningOrb.h"

void NCreatureMode::CModeSummonerLightningOrb::OnDeactivate()
{
    CModeStandBase::OnDeactivate();
    if (IS_THING_ALIVE(&GetParentThing())) {
        if (GetParentThing().GetType() == 1)
            static_cast<CThingAICreature&>(GetParentThing()).SuspendAI(false, this);
        GetParentThing().RemoveTC(TCI_ELECTROCUTE_ON_TOUCH);
    }
    if (IS_THING_ALIVE(POrbChargeEffect))
        POrbChargeEffect->Kill(true);
    if (IS_THING_ALIVE(PChargeEffect))
        PChargeEffect->Kill(true);
}
