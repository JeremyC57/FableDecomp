// CMeleeCombatAbilityDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the implicit
//   ~CMeleeCombatAbilityDef, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCMeleeCombatAbilityDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00458C4A, 28 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x01234D5C, whose RTTI type
//   descriptor is .?AVCMeleeCombatAbilityDef@@ (rtti-vtables-full.tsv; its only slot).
// Name (NF528, 2026-11-30, HP30 header_lane screen "opt-in"): Ego_r.pdb + FableWin.pdb ??_GCMeleeCombatAbilityDef@@UAEPAXI@Z; Ego_d carved names ??_ECMeleeCombatAbilityDef@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CMeleeCombatAbilityDef_ScalarDeletingDestructor@@YIPAXPAXHI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CMeleeCombatAbilityDef.h under the existing opt-in(s) FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27+FABLE_RETAIL_DEF_CLASS_BASE+FABLE_RETAIL_CDEFSTRINGTABLE+FABLE_RETAIL_CCHARSTRING, defined row-side (R522-1; HP30 header_lane screen "opt-in")).
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CMeleeCombatAbilityDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCMeleeCombatAbilityDefDeletingDestructor(const CMeleeCombatAbilityDef* p)
{
    delete new CMeleeCombatAbilityDef(*p);   // implicit copy constructor (ruling NF526-1 form): the default ctor ??0 is a landed strong row
}
}
