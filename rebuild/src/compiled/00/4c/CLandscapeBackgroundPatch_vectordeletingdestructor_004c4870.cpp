// NGraphicAppearance::CPrimitive::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x004C4160, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCPrimitive@NGraphicAppearance@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C4870, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: No PDB lists this ??_G; the class is fixed by the destructor it calls: calls 004c4160, landed ??1CPrimitive@NGraphicAppearance@@QAE@XZ;
//   ~CPrimitive 0x004C4160 is called by CTCGraphicAppearance::RemovePrimitive 0x004BF920. FableWin has the same use as
//   ??_G_Node@?$_List_nod@VCPrimitive@NGraphicAppearance@@ (Dinkumware list node); STLport destroys the element itself, hence ??_GCPrimitive. No
//   other deleting destructor calls that destructor.
// Callees: ??1CPrimitive@NGraphicAppearance@@QAE@XZ 0x004C4160, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "engine/NGraphicAppearance_CPrimitive.h"

namespace {
void EmitCPrimitiveDeletingDestructor(NGraphicAppearance::CPrimitive* p)
{
    p->~CPrimitive();
}
}
