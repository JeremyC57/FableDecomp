// C3DSkeletalMorphParameter::CShared::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x00A46D90, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCShared@C3DSkeletalMorphParameter@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A46FA0, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object ./Debug/lib_3d_skeletal_morph.obj, symbol 65); one PDB set is enough.
// Callees: ??1CShared@C3DSkeletalMorphParameter@@QAE@XZ 0x00A46D90, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Model: engine/C3DSkeletalMorph.h, as 0x00A46D90.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_C3DSKELETALMORPHPARAMETER_CSHARED
#include "fable_string.h"
#include "engine/C3DSkeletalMorph.h"

namespace {
void EmitCSharedDeletingDestructor(C3DSkeletalMorphParameter::CShared* p)
{
    p->~CShared();
}
}
