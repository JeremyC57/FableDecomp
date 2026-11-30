// CAIStateGroup_CreatureSeekEnemyUnderground::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the implicit
//   ~CAIStateGroup_CreatureSeekEnemyUnderground, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCAIStateGroup_CreatureSeekEnemyUnderground@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090109E, 38 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0128C90C, whose RTTI type
//   descriptor is .?AVCAIStateGroup_CreatureSeekEnemyUnderground@@ (rtti-vtables-full.tsv; its only slot).
// Name (NF528, 2026-11-30, HP30 header_lane screen "opt-in"): FableWin.pdb ??_GCAIStateGroup_CreatureSeekEnemyUnderground@@UAEPAXI@Z; Ego_d carved names ??_ECAIStateGroup_CreatureSeekEnemyUnderground@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CAIStateGroup_CreatureSeekEnemyUnderground_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CAIStateGroup_CreatureSeekEnemyUnderground.h under the existing opt-in(s) FABLE_RETAIL_CAISTATEGROUPBASE+FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS+FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS, defined row-side (R522-1; HP30 header_lane screen "opt-in")).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroup_CreatureSeekEnemyUnderground.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCAIStateGroup_CreatureSeekEnemyUndergroundDeletingDestructor(const CAIStateGroup_CreatureSeekEnemyUnderground* p)
{
    delete new CAIStateGroup_CreatureSeekEnemyUnderground(*p);   // implicit copy constructor (ruling NF526-1 form): the default ctor ??0 is a landed strong row
}
}
