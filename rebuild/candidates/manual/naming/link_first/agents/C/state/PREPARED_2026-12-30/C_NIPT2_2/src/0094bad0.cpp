// CAIStateGroup_MinionHawkingFromStall::OnReplace() -- drop the customer pointer and stop the creature's speech.
// Leaf: ?OnReplace@CAIStateGroup_MinionHawkingFromStall@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094BAD0, length 77 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, SetPItem @ 0x00A01B90 (twice),
// GetPItem @ 0x00A01B50, ~CBaseIntelligentPointer @ 0x00A01C10 on the converting temporary (vtable 0x0123E7D8 =
// CIntelligentPointer<CThingCreatureBase>), then the creature's NCreatureAI::StopSpeaking @ 0x00864580 (__fastcall,
// the creature in ecx).
// `Customer = 0` on the member at +0x18 is the converting-temporary + inline `SetPItem(other.GetPItem())` shape;
// the temporary is destroyed before the creature call. Class and members (Customer +0x18) from the shared header.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_NCREATUREAI_SPEAKING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/NCreatureAI.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MinionHawkingFromStall.h"

void CAIStateGroup_MinionHawkingFromStall::OnReplace()
{
    Customer = 0;
    NCreatureAI::StopSpeaking(GetCreature());
}
