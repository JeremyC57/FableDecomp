// CAreaOfEffectAttackDef::operator=(const CAreaOfEffectAttackDef&) -- the base assignment, then the four members in declaration order
// Leaf: ??4CAreaOfEffectAttackDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe @ 0x004E6CC6, 45 bytes. Callee: CParentDefClassBase::operator= 0x00431ED0.
// Members: TrapIndex, ExplosionIndex, ObstructionRadius, ObstructionLifeTime (+0x3C..+0x48).
// Name: Ego_r.pdb / FableWin.pdb, whose type records flag it compiler-generated; so it is inline (pick-any) here and its body is written
//   out. The only caller is CAreaOfEffectAttackDef::Copy (a tail jump). Was a stand-in named after the address.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CAREAOFEFFECTATTACKDEF_ASSIGN
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CAreaOfEffectAttackDef.h"

inline CAreaOfEffectAttackDef& CAreaOfEffectAttackDef::operator=(const CAreaOfEffectAttackDef& other)
{
    CParentDefClassBase::operator=(other);
    TrapIndex = other.TrapIndex;
    ExplosionIndex = other.ExplosionIndex;
    ObstructionRadius = other.ObstructionRadius;
    ObstructionLifeTime = other.ObstructionLifeTime;
    return *this;
}

namespace {
// Fidelity: scaffolding, not retail: takes the address, so that VC7.1 emits the inline function. Never called.
typedef CAreaOfEffectAttackDef& (CAreaOfEffectAttackDef::*TAssign)(const CAreaOfEffectAttackDef&);
TAssign ReferenceAssign()
{
    return &CAreaOfEffectAttackDef::operator=;
}
}
