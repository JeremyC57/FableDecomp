// C3DPositionInterpolator::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GC3DPositionInterpolator@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C20F0, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x0123981C, whose RTTI type
//   descriptor is .?AVC3DPositionInterpolator@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_d carved names ??_GC3DPositionInterpolator@@UAEPAXI@Z; FableWin.pdb ??_EC3DPositionInterpolator@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?C3DPositionInterpolator_scalar_deleting_destructor@@YIPAXPAVC3DPositionInterpolator@@HI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/C3DPositionInterpolator.h under the existing opt-in(s) FABLE_RETAIL_BASE_OBJECT+FABLE_RETAIL_CCLASS+FABLE_RETAIL_DEF_CLASS_BASE+FABLE_RETAIL_CTCBASE+FABLE_RETAIL_CTHING+FABLE_RETAIL_C3DVECTOR+FABLE_RETAIL_CIVCOUNTEDPOINTER+FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN+FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER+FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES+FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE+FABLE_RETAIL_CIENGINE+FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT+FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FLARE+FABLE_RETAIL_CTCGRAPHICAPPEARANCE_RANDOMMORPH+FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FULLSCALE+FABLE_RETAIL_C3DPOSITIONINTERPOLATOR+FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE+FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_IMPLICIT_DTOR+FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR, defined row-side (R522-1); no header edit).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FLARE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_RANDOMMORPH
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FULLSCALE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/C3DAnimationInterpolator.h"
#include "engine/C3DPositionInterpolator.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitC3DPositionInterpolatorDeletingDestructor(const C3DPositionInterpolator* p)
{
    delete new C3DPositionInterpolator(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
