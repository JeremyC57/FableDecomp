// CCountedPointer<CVillageTaskPatrol>::`scalar deleting destructor'(unsigned int flags) -- destroy, free the block when bit 0 of the flags is set, return this
// Leaf: ??_G?$CCountedPointer@VCVillageTaskPatrol@@@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065E951, 28 bytes, thiscall `ret 4`; size TU. Nothing in Fable.exe calls it.
// Name: written by the compiler for a class with a non-virtual destructor; the PDBs hold this member for other T (FableWin.pdb
//   ??_G?$CCountedPointer@VCComponent@NUISystem@@@@QAEPAXI@Z). T comes from the callee.
// Callees: CCountedPointer<CVillageTaskPatrol>::ReleaseData 0x0065D507 (the inline destructor), operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // the destructor is { ReleaseData(); } inline, ReleaseData is called
#include "engine/CCountedPointer.h"
class CVillageTaskPatrol;
#pragma optimize("s", on)
namespace {
// Fidelity: scaffolding, not retail: a delete-expression of the header class makes VC7.1 write its scalar deleting destructor (as for
// 0x00AD79C0). Internal to this unit; never called.
void EmitDeletingDestructor(CCountedPointer<CVillageTaskPatrol>* pointer)
{
    delete pointer;
}
}
