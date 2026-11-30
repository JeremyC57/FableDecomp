// CAIStateGroup_KidWatchHopscotch::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the implicit
//   ~CAIStateGroup_KidWatchHopscotch, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCAIStateGroup_KidWatchHopscotch@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FFBC8, 38 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0128BB54, whose RTTI type
//   descriptor is .?AVCAIStateGroup_KidWatchHopscotch@@ (rtti-vtables-full.tsv; its only slot).
// Name (NF528, 2026-11-30, HP30 header_lane screen "opt-in"): Ego_d carved names ??_GCAIStateGroup_KidWatchHopscotch@@UAEPAXI@Z; FableWin.pdb ??_ECAIStateGroup_KidWatchHopscotch@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CAIStateGroup_KidWatchHopscotch_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CAIStateGroup_KidWatchHopscotch.h under the existing opt-in(s) FABLE_RETAIL_CAISTATEGROUPBASE+FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS+FABLE_RETAIL_CTHINGAICREATURE+FABLE_RETAIL_CTHINGCREATUREBASE+FABLE_RETAIL_CTHINGPHYSICAL, defined row-side (R522-1; HP30 header_lane screen "opt-in")).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#include "fable_string.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_KidWatchHopscotch.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCAIStateGroup_KidWatchHopscotchDeletingDestructor(const CAIStateGroup_KidWatchHopscotch* p)
{
    delete new CAIStateGroup_KidWatchHopscotch(*p);   // implicit copy constructor (ruling NF526-1 form): the default ctor ??0 is a landed strong row
}
}
