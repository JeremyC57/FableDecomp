// CMeleeCombatAbilityDef::~CMeleeCombatAbilityDef() -- the compiler-generated destructor of the header class: ~CHeroAbilityStatPackage
//   (StatsNeeded +0x68), the ValidWeaponClasses vector's storage freed (+0x50), then ~CParentDefClassBase (tail jump)
// Leaf: ??1CMeleeCombatAbilityDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00458C66, 33 bytes, thiscall. Identity: Ego_r.pdb ??1CMeleeCombatAbilityDef@@UAE@XZ; the landed
//   ??_GCMeleeCombatAbilityDef row 0x00458C4A calls it (reloc_bindings witness 00458c4a) and its object already carries this
//   implicit destructor, pk EQ at 0x00458C66.
// Port (NF530, 2026-11-30): was the stand-in ?CTCAssassinRush_FinishMove@@YIXPAVCTCAssassinRush@@@Z on a row-local model.
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CMeleeCombatAbilityDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit destructor (the row's leaf) as its COMDAT.
// Internal to this TU (anonymous namespace); never called.
void EmitCMeleeCombatAbilityDefDestructor(CMeleeCombatAbilityDef* p)
{
    p->CMeleeCombatAbilityDef::~CMeleeCombatAbilityDef();
}
}
