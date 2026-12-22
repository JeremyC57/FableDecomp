// CSpecialAbilitiesElectrocutedEffectDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: ~CSpecialAbilitiesElectrocutedEffectDef 0x00457ED6, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCSpecialAbilitiesElectrocutedEffectDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00457EBA, 28 bytes, thiscall, `ret 4`
// Identity: slot 0 of vtable 0x01234744 (RTTI .?AVCSpecialAbilitiesElectrocutedEffectDef@@). Form of the landed 0x00456851.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY   // the scaffold below copies the class; the vector copy constructors stay out of this object
#include "engine/CSpecialAbilitiesElectrocutedEffectDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf). Never called.
void EmitCSpecialAbilitiesElectrocutedEffectDefDeletingDestructor(const CSpecialAbilitiesElectrocutedEffectDef* p)
{
    delete new CSpecialAbilitiesElectrocutedEffectDef(*p);   // implicit copy constructor: the default constructor is a landed strong row
}
}
