// CSpecialAbilitiesEnflameDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: ~CSpecialAbilitiesEnflameDef 0x0045775A, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCSpecialAbilitiesEnflameDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045773E, 28 bytes, thiscall, `ret 4`
// Identity: slot 0 of vtable 0x01234334 (RTTI .?AVCSpecialAbilitiesEnflameDef@@). Form of the landed 0x00456851.
#include "stlport/fable_vector_float_copy_size.h"   // 0x00477428
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESENFLAMEDEF_TRANSFER
#define FABLE_RETAIL_CSPECIALABILITIESENFLAMEDEF_COPY_DECLS
#define FABLE_RETAIL_CSPECIALABILITIESENFLAMEDEF_DEF_OVERRIDES
#include "engine/CSpecialAbilitiesEnflameDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf). Never called.
void EmitCSpecialAbilitiesEnflameDefDeletingDestructor(const CSpecialAbilitiesEnflameDef* p)
{
    delete new CSpecialAbilitiesEnflameDef(*p);   // implicit copy constructor: the default constructor is a landed strong row
}
}
