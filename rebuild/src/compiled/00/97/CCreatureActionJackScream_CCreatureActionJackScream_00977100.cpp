// Leaf: ??0CCreatureAction_JackScream@@QAE@AAVCThingCreatureBase@@@Z
// CCreatureAction_JackScream::CCreatureAction_JackScream(CThingCreatureBase&) -- base CCombatActionBase(owner, 250, GetSoundPair(owner, "SWORD_SWING")), an empty mode pointer, animation "SCREAM_INTO"
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00977100, length 133 bytes (+ int3 padding). Vtable 0x01297CB4.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, GetSoundPair @ 0x008561A0, CCombatActionBase::CCombatActionBase(
// CThingCreatureBase*, long, const CSoundPair&) @ 0x00858030, CCharString::~CCharString @ 0x0099EAE0, SetCombatAnimation @ 0x008574D0.
// Shape: the one-argument combat-action family; after the vtable store the two words of PModeCountedPointer (CCountedPointer<CModeJackOfBladesScream>,
// Data/Info, PDB +0x12c/+0x130 = retail +0x114/+0x118) are zeroed through one register by the member's inline constructor; the name is a scoped local.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_VT_CCREATUREACTION_JACKSCREAM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_JACK_STAGE3_ACTIONS_PASS26
#define FABLE_RETAIL_CCREATUREACTION_JACKSCREAM_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_JackScream.h"
CCreatureAction_JackScream::CCreatureAction_JackScream(CThingCreatureBase& owner)
    : CCombatActionBase(owner, 250, GetSoundPair(owner, "SWORD_SWING"))
{
    {
        CCharString name("SCREAM_INTO", -1);
        SetCombatAnimation(name);
    }
}

namespace {
void ReferenceDestructor(CCreatureAction_JackScream& action) { action.CCreatureAction_JackScream::~CCreatureAction_JackScream(); }   // Fidelity: scaffolding, not retail; unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
