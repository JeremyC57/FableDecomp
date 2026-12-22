// CMaterialDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: ~CMaterialDef 0x00455D44, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCMaterialDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00455D28, 28 bytes, thiscall, `ret 4`
// Identity: slot 0 of vtable 0x012336DC (RTTI .?AVCMaterialDef@@). Form of the landed 0x00456851.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CMATERIALDEF_RTTI_DECLS
#define FABLE_RETAIL_CMATERIALDEF_DEF_OVERRIDES
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY   // the scaffold below copies the class; the vector copy constructors stay out of this object
#include "engine/CMaterialDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf). Never called.
void EmitCMaterialDefDeletingDestructor(const CMaterialDef* p)
{
    delete new CMaterialDef(*p);   // implicit copy constructor: the default constructor is a landed strong row
}
}
