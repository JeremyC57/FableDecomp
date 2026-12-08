// CThingAICreature::SetHomeBuilding(CThingBuilding*) -- assigns the HomeBuilding (+0x168) intelligent pointer from a CIntelligentPointer<CThingBuilding> temporary
// Leaf: ?SetHomeBuilding@CThingAICreature@@QAEXPAVCThingBuilding@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00512210, 74 bytes, thiscall `ret 4` (out-of-line COMDAT of the inline member).
// NFB11 run b12a12 (acctB_b12a12): name from Ego_r.pdb + FableWin.pdb (?AssignTarget_00512210@CClass_00512210... was a made-up AssignTarget class); B's 0x00502E90 already
//   binds this spelling. The body is engine/CThingAICreature.h's FABLE_RETAIL_CTHINGAICREATURE_RELATIONS inline member (B's opt-in);
//   retail keeps this out-of-line copy for the call sites it does not expand, so one member-pointer use makes VC7.1 emit it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_RELATIONS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBUILDING
#include "fable_string.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"

// Emission helper: takes the member's address so the inline body is emitted out of line.
void (CThingAICreature::*g_SetHomeBuilding)(CThingBuilding*) = &CThingAICreature::SetHomeBuilding;
