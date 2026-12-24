// CTCTargetingAI::HasThingsToNotAttack() const -- is any thing on the list that this creature must not attack
// Leaf: ?HasThingsToNotAttack@CTCTargetingAI@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007F6150, 15 bytes; ThingsToNotAttack +0x48.
// Name: Ego_r.pdb and FableWin.pdb. The neighbours are ClearAllThingsToNotAttack 0x007F6160 and IsThingValidTarget 0x007F6170, over the same list; the only caller,
//   CAIStateGroup_WanderAroundInitialPos::IsRunnable 0x00911A00, asks the TCI_TARGETING component, and the state's Update clears the list.
//   The old name CTCUserActionPointBase::IsActionPointFree came from another function with the same bytes.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCTARGETINGAI_ATTACK
#include "engine/CThing.h"
#include "engine/CTargetingDef.h"
#include "engine/CTCTargetingAI.h"

bool CTCTargetingAI::HasThingsToNotAttack() const
{
    return !ThingsToNotAttack.empty();
}
