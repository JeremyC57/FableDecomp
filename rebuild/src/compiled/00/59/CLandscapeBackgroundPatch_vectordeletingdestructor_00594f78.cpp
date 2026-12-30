#pragma optimize("s", on)
// CVirtualKeyboard::`scalar deleting destructor'(unsigned int flags) -- destroy, free the block when bit 0 of the flags is set, return this
// Leaf: ??_GCVirtualKeyboard@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00594F78, 28 bytes, thiscall `ret 4`; size TU.
// Name: Ego_d.pdb and FableWin.pdb.
// Callees: CVirtualKeyboard::~CVirtualKeyboard 0x00851720, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CVIRTUALKEYBOARD
#include "engine/CVirtualKeyboard.h"
namespace {
// Fidelity: scaffolding, not retail: a delete-expression of the header class makes VC7.1 write its scalar deleting destructor (as for
// 0x00AD79C0). Internal to this unit; never called.
void EmitDeletingDestructor(CVirtualKeyboard* keyboard)
{
    delete keyboard;
}
}
