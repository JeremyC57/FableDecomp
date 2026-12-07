// NCreatureMode::CModeSummonerSummon::OnDeactivate() -- the CModeStandBase OnDeactivate, then, when the parent thing is an AI creature (class type 1),
//   SuspendAI(false, 0)
// Leaf: ?OnDeactivate@CModeSummonerSummon@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D6900, 28 bytes, thiscall; vftable 0x01282BA0 slot 6 (its only reference). PDB spelling Ego_r 0x00817C80 + FableWin 0x0285DFE0.
// Callees: CModeStandBase::OnDeactivate 0x00861D00 (?OnDeactivate@CModeStandBase@@UAEXXZ, Ego_r + FableWin), CThingAICreature::SuspendAI(bool, void*) 0x00833A10.
// Port + respell (agent BEH42, run uMS): was the made-up self ?CModeChargeForcePush_OnActivate@@YIXPAUCModeChargeForcePush@@@Z on a row-local
//   model calling the base through the made-up free stand-in ?CMode_Base_OnActivate@@YIXPAX@Z; now the member of the shared header class
//   engine/NCreatureMode_CModeSummonerSummon.h over engine/CModeStandBase.h (_ACTIVATE / _DEACTIVATE) and CThingAICreature.h (the landed
//   CModeDrained::OnDeactivate 0x008DA7A0 form: GetParentThing().GetType() == 1, static_cast to CThingAICreature&).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED   // SuspendAI(bool, void*) declaration (Ego_r + FableWin ?SuspendAI@CThingAICreature@@QAEX_NPAX@Z)
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/NCreatureMode_CModeSummonerSummon.h"

void NCreatureMode::CModeSummonerSummon::OnDeactivate()
{
    CModeStandBase::OnDeactivate();
    if (GetParentThing().GetType() == 1)
        static_cast<CThingAICreature&>(GetParentThing()).SuspendAI(false, 0);
}
