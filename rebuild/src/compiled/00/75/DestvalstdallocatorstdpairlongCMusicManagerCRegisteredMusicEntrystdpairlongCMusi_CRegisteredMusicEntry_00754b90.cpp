// CEnginePrimitiveAttachmentInfo::~CEnginePrimitiveAttachmentInfo() -- the compiler-generated destructor: destroys the child dummy name, then the parent dummy name
// Leaf: ??1CEnginePrimitiveAttachmentInfo@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00754B90; no vftable store.
// Name: FableWin.pdb 0x025B4920, in tc_look.obj; the row ends the CTCLook unit, and no other destructor of that object file has two strings at +0x04 and +0x0C.
//   The offsets are those of Ego_r.pdb. The type records of Ego_r.pdb and FableWin.pdb mark the destructor of this class compiler-generated.
// Form: the implicit destructor of the shared class with an emission harness, as the landed 0x00A44610.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CEnginePrimitiveAttachmentInfo.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit destructor (the row's leaf) as its COMDAT. Never called.
typedef CEnginePrimitiveAttachmentInfo TDestroyed;
void EmitDestructor_00754b90(TDestroyed* p)
{
    p->TDestroyed::~TDestroyed();
}
}
