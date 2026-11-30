// CAIStateGroup_ScreamerPursueTarget::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the implicit
//   ~CAIStateGroup_ScreamerPursueTarget, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCAIStateGroup_ScreamerPursueTarget@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00901AAD, 38 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0128CF44, whose RTTI type
//   descriptor is .?AVCAIStateGroup_ScreamerPursueTarget@@ (rtti-vtables-full.tsv; its only slot).
// Name (NF528, 2026-11-30, HP30 header_lane screen "opt-in"): FableWin.pdb ??_GCAIStateGroup_ScreamerPursueTarget@@UAEPAXI@Z; Ego_d carved names ??_ECAIStateGroup_ScreamerPursueTarget@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CAIStateGroup_ScreamerPursueTarget_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CAIStateGroup_ScreamerPursueTarget.h under the existing opt-in(s) FABLE_RETAIL_CAISTATEGROUPBASE+FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS+FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS, defined row-side (R522-1; HP30 header_lane screen "opt-in")).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroup_ScreamerPursueTarget.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCAIStateGroup_ScreamerPursueTargetDeletingDestructor(const CAIStateGroup_ScreamerPursueTarget* p)
{
    delete new CAIStateGroup_ScreamerPursueTarget(*p);   // implicit copy constructor (ruling NF526-1 form): the default ctor ??0 is a landed strong row
}
}
