// CCreatureAction_Drink::CCreatureAction_Drink(CThingCreatureBase&, CThing&) -- creature action playing a random loaded "SCRIPT_HERO_DRINK" animation (speeds -1.0/0.0, silent sound pair) holding the thing to drink and an empty previously-carried pointer
// Leaf: ??0CCreatureAction_Drink@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00843510, length 154 bytes, `ret 8`. Vtable 0x0127473C.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, GetRandomLoadedAnim (__fastcall: owner in ecx,
//          name in edx) @ 0x006924B0, CCreatureActionBase::CCreatureActionBase(owner, float, float, CAnimationEntry*,
//          const CSoundPair&, long, long) @ 0x00693B30, CCharString::~CCharString @ 0x0099EAE0,
//          CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CBaseIntelligentPointer::SetPItem @ 0x00A01B90
//          (CIntelligentPointer<CThing> vtable 0x01238C6C).
// Shape: the literal converts implicitly to a CCharString temporary built first and re-addressed with `lea` for the
//   lookup; with the 0.0f speed among the arguments the zeros stay immediates (as 0x00916590); the temporary dies
//   after the base call; then the vtable store and the two pointer members, each addressed once in edi: PThingToDrink
//   (base ctor, vtable, SetPItem(drink)) and the default PThingPreviouslyCarrying (base ctor, vtable).
// Layout: Ego_r.pdb puts the pointers at +0xb4/+0xbc (PDB CCreatureActionBase 0xb4 bytes, retail 0xa8): +0xa8/+0xb0 here.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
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
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_CCREATUREACTION_DRINK_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_Drink.h"
CCreatureAction_Drink::CCreatureAction_Drink(CThingCreatureBase& owner, CThing& drink)
    : CCreatureActionBase(owner, -1.0f, 0.0f, GetRandomAnimFromName(owner, "SCRIPT_HERO_DRINK"), CSoundPair(), 0, 0)
    , PThingToDrink(&drink)
    , PThingPreviouslyCarrying()
{
}
