// CEngineInternalAttachedPrimitive::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCEngineInternalAttachedPrimitive@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B3ACD0, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x012A1A04, whose RTTI type
//   descriptor is .?AVCEngineInternalAttachedPrimitive@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_r.pdb + FableWin.pdb ??_GCEngineInternalAttachedPrimitive@@UAEPAXI@Z; Ego_d carved names ??_ECEngineInternalAttachedPrimitive@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?CEngineInternalAttachedPrimitive_scalar_deleting_destructor@@YIPAXPAVCEngineInternalAttachedPrimitive@@HI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CEngineInternalAttachedPrimitive.h under the existing opt-in(s) FABLE_RETAIL_DEF_CLASS_BASE+FABLE_RETAIL_CCHARSTRING+FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE+FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED+FABLE_RETAIL_CENGINEPRIMITIVEHANDLE+FABLE_RETAIL_CIVCOUNTEDPOINTER+FABLE_RETAIL_CENGINEINTERNALATTACHEDPRIMITIVE_TRANSFORMS+FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY+FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY_PREMULTIPLY, defined row-side (R522-1); no header edit).
// Copies (GEN5, 2026-12-22): the opt-in FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29 makes the base destructors inline, as retail's deleting destructors of CEnginePersistentPrimitiveBase / CEngineInternalPrimitiveBase prove; the pick-any copies this unit emits now equal their homes.
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#pragma optimize("t",on)
#include "engine/CEnginePrimitiveHandle.h"
#pragma optimize("",on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_PARTICLE_GROUP_DESTRUCTOR_PASS29
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER   // slots 7 and 8 in retail order
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEINTERNALATTACHEDPRIMITIVE_TRANSFORMS
#define FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY
#define FABLE_RETAIL_CMATRIX3X4_SETMULTIPLY_PREMULTIPLY
#include "engine/CEngineInternalAttachedPrimitive.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCEngineInternalAttachedPrimitiveDeletingDestructor(const CEngineInternalAttachedPrimitive* p)
{
    delete new CEngineInternalAttachedPrimitive(*p);   // implicit copy constructor (rulings NF526-1, NF528-2)
}
}
