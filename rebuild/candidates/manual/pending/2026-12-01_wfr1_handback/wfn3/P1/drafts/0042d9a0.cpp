// CDefPointeeBase::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the inline ~CDefPointeeBase
//   (its vftable store 0x01230BA0, then the out-of-line ~CResource 0x009FC550), then operator delete when bit 0 of the flags is set;
//   returns this
// Leaf: ??_GCDefPointeeBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042D9A0, 36 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x01230BA0, whose RTTI type
//   descriptor is .?AVCDefPointeeBase@@ (rtti-vtables-full.tsv).
// Name (wfn3 F-B1-5): Ego_d carved names ??_GCDefPointeeBase@@UAEPAXI@Z (one PDB); FableWin.pdb ??_ECDefPointeeBase@@UAEPAXI@Z, the
//   vftable slot spelling. Was ?ScalarDeletingDestructor@CDefPointeeBase@@QAEPAXI@Z on a row-local class with the vftable as a datum
//   (?g_vtable@@3PAPAXA); now the member VC7.1 emits for the shared header class (engine/CDefPointeeBase.h, no opt-in, no header edit).
// Callees: ??_7CDefPointeeBase@@6B@ 0x01230BA0, CResource::~CResource 0x009FC550, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointeeBase.h"
namespace {
// Fidelity: scaffolding, not retail: the qualified call expands the header's inline destructor, whose vftable store makes VC7.1 emit
// the class's vftable and with it the scalar deleting destructor (the row's leaf). Internal to this TU; never called.
void EmitCDefPointeeBaseDeletingDestructor(CDefPointeeBase* p)
{
    p->CDefPointeeBase::~CDefPointeeBase();
}
}
