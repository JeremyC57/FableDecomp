// CCreatureAction_ScorpionCharge::CCreatureAction_ScorpionCharge(CThingCreatureBase&, CThing&, float) -- base CCombatActionBase(owner, target, 150, GetSoundPair(owner, "SWORD_SWING")), name set through the setter, then ChargeDistance and StartPos = owner position
// Leaf: ??0CCreatureAction_ScorpionCharge@@QAE@AAVCThingCreatureBase@@AAVCThing@@M@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C4EA0, length 163 bytes (+ int3 padding).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, GetSoundPair @ 0x008561A0 (__fastcall, hidden
// CSoundPair result), CCombatActionBase::CCombatActionBase @ 0x00857F30, CCharString::~CCharString @ 0x0099EAE0,
// CCombatActionBase::SetCombatAnimation @ 0x008574D0, CThing::GetPos @ 0x004C73D0.
// Shape: the ScorpionChargeStrike family constructor (landed 0x008C4F50) plus two body assignments after the
// name setter: the float argument copied as an integer move to +0x114, then the owner's position copied through
// `lea ecx,[esi+118h]` (C3DVector with a user copy constructor and the implicit assignment). `ret 0Ch`: three
// arguments. Vtable 0x01281024.
// Layout: engine/CCreatureAction_ScorpionCharge.h places ChargeDistance at +0x12c / StartPos at +0x130 (PDB
// CCombatActionBase is 0x12c bytes, retail 0x114), so `this` is modelled locally 24 bytes lower.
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
#define FABLE_RETAIL_CCREATUREACTION_SCORPIONCHARGE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_SCORPIONCHARGE_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_ScorpionCharge.h"
CCreatureAction_ScorpionCharge::CCreatureAction_ScorpionCharge(CThingCreatureBase& owner, CThing& target, float chargeDistance)
    : CCombatActionBase(owner, target, 150, GetSoundPair(owner, "SWORD_SWING"))
{
    {
        CCharString name("CHARGE_LOOP", -1);
        SetCombatAnimation(name);
    }
    ChargeDistance = chargeDistance;
    StartPos = owner.GetPos();
}
