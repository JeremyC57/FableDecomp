// NUISystem::CAction::`scalar deleting destructor'(unsigned int)
// Leaf: ??_GCAction@NUISystem@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00428D39, thiscall, `ret 4`; size-optimised unit; nothing in Fable.exe refers to it.
// Name: FableWin.pdb and Ego_d.pdb. Callee: CAction::~CAction 0x0053FD00.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CACTION_ORIGINAL_DTOR_DECL_PASS26
#include "engine/NUISystem_CAction.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace {
// Fidelity: scaffolding, not retail: makes the compiler emit the deleting destructor.
void DeleteObject(NUISystem::CAction* object) { delete object; }
}
