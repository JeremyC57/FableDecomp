// CHeroAbilityDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: ~CHeroAbilityDef 0x004560A9, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCHeroAbilityDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045608D, 28 bytes, thiscall, `ret 4`
// Identity: slot 0 of vtable 0x01233974 (RTTI .?AVCHeroAbilityDef@@). Form of the landed 0x00456851.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHEROABILITYDEF_TRANSFER
#define FABLE_RETAIL_CHEROABILITYDEF_DEF_OVERRIDES
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY   // the scaffold below copies the class; the vector copy constructors stay out of this object
#include "engine/CHeroAbilityDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf). Never called.
void EmitCHeroAbilityDefDeletingDestructor(const CHeroAbilityDef* p)
{
    delete new CHeroAbilityDef(*p);   // implicit copy constructor: the default constructor is a landed strong row
}
}
