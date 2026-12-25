// CCreatureAction_CastStrengthMultiStrike::CCreatureAction_CastStrengthMultiStrike(CThingCreatureBase&, CThing&, long) -- base CCombatActionBase(owner, target, 150, GetSoundPair(owner, "VITAL_STRIKE")), own vtable (0x0128764C), NumberOfStrikes from the argument
// Leaf: ??0CCreatureAction_CastStrengthMultiStrike@@QAE@AAVCThingCreatureBase@@AAVCThing@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E6A70, length 97 bytes (+ int3 padding).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, GetSoundPair @ 0x008561A0 (`__fastcall`: ecx hidden result,
// edx owner; the name on the stack), CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&)
// @ 0x00857F30, CCharString::~CCharString @ 0x0099EAE0.
// Shape: the sound name is an implicit conversion temporary (built first, re-addressed with `lea`); the 8-byte CSoundPair
// result lands in a frame temporary through the hidden pointer and goes by reference to the base; after the temporary dies
// the count argument is loaded before `pop edi` and stored after the vtable. `ret 0Ch`: three arguments.
// Layout: engine/CCreatureAction_CastStrengthMultiStrike.h has NumberOfStrikes at the PDB's +0x12c; retail CCombatActionBase
// is 0x114 bytes, so `this` is modelled locally with the member at +0x114.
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
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_CASTSTRENGTHMULTISTRIKE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_CASTSTRENGTHMULTISTRIKE_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_CastStrengthMultiStrike.h"
CCreatureAction_CastStrengthMultiStrike::CCreatureAction_CastStrengthMultiStrike(CThingCreatureBase& owner, CThing& target, long numberOfStrikes)
    : CCombatActionBase(owner, target, 150, GetSoundPair(owner, "VITAL_STRIKE"))
    , NumberOfStrikes(numberOfStrikes)
{
}
