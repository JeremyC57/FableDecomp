// CThingCreatureBase::IsAbleToStrafe() const -- whether the creature's definition lets it strafe: CThingCreatureDef::AbleToStrafe
// Leaf: ?IsAbleToStrafe@CThingCreatureBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006621A0, 15 bytes, thiscall: `mov eax,[ecx+0E0h] ; mov al,[eax+148h] ; shr al,1 ; and al,1 ; ret`
//   (CThingCreatureBase::PDef +0xE0; CThingCreatureDef flag block +0x148, AbleToStrafe the second bit: Ego_r +336 less the two STLport
//   vector shrinks, LeaveDeadCreature / AbleToStrafe / CreateDummyOnDeath ... in Ego_r order).
// Identity (two sources): Ego_r.pdb 0x0053D020 / FableWin.pdb 0x01D9D1D0 ?IsAbleToStrafe@CThingCreatureBase@@QBE_NXZ; Ego_r order
//   MakeNoise / GetEyeGraphic / GetCombatType / GetDamageMultiplier / GetDamageMeleeUnarmed / IsAbleToStrafe / IsFreeToFinishAction /
//   IsFreeToPerformAction = retail 0x00662110 / 0x00662160 / ... / 0x006621A0 / 0x006621C0 / 0x00662210; the landed binders (0x0097E140,
//   0x0093E2D0, 0x00955620, ...) already call it so (reloc_bindings, CThingCreatureBase.h).
// Name fix (agent BEH34 2026-12-07): was the stand-in `S::M` (?M@S@@QAEDXZ, catalog label
//   CPersistContext_TransferableSubComponent<CCreatureStatsDef>::AreDefaultValsApplied, propagated) over padded local structs; now the
//   shared retail headers (the landed GetDefHoverSlowSpeed 0x006620E0 form).
#define FABLE_RETAIL_CTHINGCREATUREDEF_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_GROUP_ACTION_FACING
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/EMovementType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingCreatureDef.h"
bool CThingCreatureBase::IsAbleToStrafe() const
{
    return PDef->AbleToStrafe;
}
