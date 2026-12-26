// Leaf: ??0CCreatureAction_RiseUp@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// CCreatureAction_RiseUp::CCreatureAction_RiseUp(CThingCreatureBase&, CThing&) -- base CCombatActionBase(owner, thing, 240, GetSoundPair(owner, null name)), animation "RISE_UP", target flag set
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0074DAC0, length 128 bytes. Vtable 0x01268C9C.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCombatActionBase::GetSoundPair(const CThingCreatureBase&, const CCharString&) @ 0x008561A0
// (`__fastcall`, CSoundPair returned through the hidden pointer), CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long,
// const CSoundPair&) @ 0x00857F30, CCharString::~CCharString @ 0x0099EAE0, CCombatActionBase::SetCombatAnimation @ 0x008574D0.
// Shape: the landed ScorpionChargeStrike shape (0x008C4F50) with a null sound name (`push -1 ; push 0`: the 0 converts implicitly
// through the defaulted length) and action code 240 (0xF0); the name is a scoped named local; the flag byte at +0x114 is a body
// assignment after the name (1 here; the one-argument overload 0x008BD880 stores 0). The thing argument is loaded after the
// sound-pair call (`mov ecx,[esp+1Ch]`), as in the landed two-argument family.
// Class (account C, 2026-12-26): the shared headers in place of the local copies; the class table has retail's 81 slots.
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
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_VT_CCREATUREACTION_RISEUP
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_RiseUp.h"
CCreatureAction_RiseUp::CCreatureAction_RiseUp(CThingCreatureBase& owner, CThing& thing)
    : CCombatActionBase(owner, thing, 240, GetSoundPair(owner, 0))
{
    {
        CCharString name("RISE_UP", -1);
        SetCombatAnimation(name);
    }
    FaceTarget = true;
}
