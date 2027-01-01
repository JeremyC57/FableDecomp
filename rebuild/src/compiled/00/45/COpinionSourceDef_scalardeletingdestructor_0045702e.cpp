// COpinionSourceDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: ~COpinionSourceDef 0x0045704A, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCOpinionSourceDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045702E, 28 bytes, thiscall, `ret 4`
// Identity: slot 0 of vtable 0x01233FF4 (RTTI .?AVCOpinionSourceDef@@). Form of the landed 0x00456851.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_COPINIONSET_COPY_DECL_ONLY   // the scaffold below copies the class; COpinionSet's copy constructor is 0x0067BF90, which calls that of vector<float> 0x00477428
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE
#define FABLE_RETAIL_OPINION_REACTION_MASK_PASS29   // enum EOpinionReactionType
#include "engine/COpinionSourceDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf). Never called.
void EmitCOpinionSourceDefDeletingDestructor(const COpinionSourceDef* p)
{
    delete new COpinionSourceDef(*p);   // implicit copy constructor: the default constructor is a landed strong row
}
}
