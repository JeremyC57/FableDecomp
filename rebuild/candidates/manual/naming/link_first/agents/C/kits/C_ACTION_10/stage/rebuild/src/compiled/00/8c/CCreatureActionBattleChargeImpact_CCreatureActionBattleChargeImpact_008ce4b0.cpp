// Leaf: ??0CCreatureAction_BattleChargeImpact@@QAE@AAVCThingCreatureBase@@V?$CIntelligentPointer@VCThing@@@@1@Z
// CCreatureAction_BattleChargeImpact::CCreatureAction_BattleChargeImpact(CThingCreatureBase&, CIntelligentPointer<CThing>, CIntelligentPointer<CThing>) -- base CCombatActionBase(owner, 145, zeroed sound), copy the two by-value thing pointers into the members, animation "ST_BATTLE_CHARGE_IMPACT"
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CE4B0, length 182 bytes (+ int3 padding), `ret 14h` (owner + two 8-byte by-value pointers).
// Vtable 0x01284664 (own class); CIntelligentPointer<CThing> vtable 0x01238C6C.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) 0x00858030, CBaseIntelligentPointer
// ctor 0x00A01B10 / GetPItem 0x00A01B50 / SetPItem 0x00A01B90 / dtor 0x00A01C10, CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0,
// SetAnimationName 0x008574D0 (manifest label "CTCInGameMenu::SetPDef" is propagated; named as in the landed 0x008CE630 family).
// Shape: the two members are copy-constructed from the by-value parameters (inline copy ctor: base ctor, derived vtable, the
// source's GetPItem, SetPItem); the scoped named animation string; the by-value parameters are destroyed by the callee at the end.
// Layout: retail CCombatActionBase is 0x114 bytes (the PDB one is 0xc larger), so the two pointers sit at +0x114 / +0x11c.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_BATTLECHARGEIMPACT_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BATTLECHARGEIMPACT_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BattleChargeImpact.h"
CCreatureAction_BattleChargeImpact::CCreatureAction_BattleChargeImpact(CThingCreatureBase& owner, CIntelligentPointer<CThing> left, CIntelligentPointer<CThing> right)
    : CCombatActionBase(owner, 145, CSoundPair())
    , Left(left)
    , Right(right)
{
    {
        CCharString name("ST_BATTLE_CHARGE_IMPACT");
        SetCombatAnimation(name);
    }
}
