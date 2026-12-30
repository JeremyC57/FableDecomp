// CSpecialAbilitiesAssassinRushDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: ~CSpecialAbilitiesAssassinRushDef 0x004570B7, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCSpecialAbilitiesAssassinRushDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045709B, 28 bytes, thiscall, `ret 4`
// Identity: slot 0 of vtable 0x0123405C (RTTI .?AVCSpecialAbilitiesAssassinRushDef@@). Form of the landed 0x00456851.
#include "stlport/fable_vector_float_copy_size.h"   // 0x00477428
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESASSASSINRUSHDEF_DEF_OVERRIDES
#include "stlport/fable_containers.h"
#include "engine/CSpecialAbilitiesAssassinRushDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf). Never called.
void EmitCSpecialAbilitiesAssassinRushDefDeletingDestructor(const CSpecialAbilitiesAssassinRushDef* p)
{
    delete new CSpecialAbilitiesAssassinRushDef(*p);   // implicit copy constructor: the default constructor is a landed strong row
}
}
