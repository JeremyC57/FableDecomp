// NUISystem::CComponent::AddChildDynamically(CCountedPointer<CComponent>& child) -- append the child, make this component its parent, then initialise it
// Leaf: ?AddChildDynamically@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00533CC0, 98 bytes, `ret 4`: Children.push_back(child) (STLport, inlined; the full path calls
//   _M_insert_overflow 0x005359D0), then the child's virtual SetParent(this) (slot 51) and Initialise() (slot 43).
// Name evidence: Ego_r.pdb 0x005AEBD0 + FableWin.pdb 0x0229F530 (the spelling above); slot 60 of the RTTI vftable of NUISystem::CComponent
//   0x0124608C, the slot engine/NUISystem_CComponent.h gives AddChildDynamically (AddChild is slot 59 = the landed 0x00533B50, the plain
//   push_back). Two landed callers (0x0052CAB0, 0x00556A40) already bind this spelling at 0x00533CC0. It wrongly defined
//   ?AddChild@CComponent@NUISystem@@...@Z, which 0x00533B50 also defines: group-1 collision.
// Class: engine/NUISystem_CComponent.h (MEMBERS: Children +0xB0) instead of the old local vtable view.
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_MEMBERS
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY        // _M_insert_overflow 0x005359D0 is called, not emitted here (retail calls it)
#include "engine/NUISystem_CComponent.h"

void NUISystem::CComponent::AddChildDynamically(CCountedPointer<CComponent>& child)
{
    Children.push_back(child);
    child->SetParent(this);
    child->Initialise();
}
