// CCreatureAction_InterruptableMidAttackAutoTurn::CCreatureAction_InterruptableMidAttackAutoTurn(const CCreatureAction_InterruptableMidAttackAutoTurn&) -- copy constructor: base copy, the required facing, the weapon pointer, the strike-end flag
// Leaf: ??0CCreatureAction_InterruptableMidAttackAutoTurn@@QAE@ABV0@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0087E690, length 115 bytes (+ int3 padding). Vtable 0x012778CC.
// Callees: CCombatActionBase::CCombatActionBase(const CCombatActionBase&) @ 0x0062F3B0, CBaseIntelligentPointer::CBaseIntelligentPointer
// @ 0x00A01B10, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Shape: `ret 4`; explicit memberwise copy: RequiredFacing (+0x114) as three dword moves through eax/ecx/edx (a vector with a
// memberwise user copy constructor over dword members, so no FPU and no `lea`), PWeapon (+0x120) through the inline intelligent-pointer
// copy constructor (its address kept in ebx), PerformedStrikeEnd (+0x128). Members = PDB names (PDB +0x12c.. sit 0x18 high).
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
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACKAUTOTURN_VIRTUAL_MODEL
#define FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_PASS30
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACKAUTOTURN_TYPED_MEMBERS
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACKAUTOTURN_CONSTRUCTORS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_InterruptableMidAttackAutoTurn.h"
CCreatureAction_InterruptableMidAttackAutoTurn::CCreatureAction_InterruptableMidAttackAutoTurn(const CCreatureAction_InterruptableMidAttackAutoTurn& other)
    : CCombatActionBase(other)
    , RequiredFacing(other.RequiredFacing)
    , PWeapon(other.PWeapon)
    , PerformedStrikeEnd(other.PerformedStrikeEnd)
{
}
