// Leaf: ?AddFakeChild@CViewport@NUISystem@@UAEXPAVCComponent@2@@Z
// NUISystem::CViewport::AddFakeChild(CComponent* child) -- append the component to the fake-child vector at +0x164 and make this viewport its parent viewport
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0053FCD0, length 48 bytes.
// Callees: vector<CComponent*>::push_back(const CComponent*&) @ 0x00486024 (manifest "Vector_PushBack"; the
// argument slot's address is passed: `lea eax,[esp+8] ; push eax`), then the child's virtual slot 90
// (+0x168: SetParentViewport(CComponent*)) with `this` pushed. The child is re-read from its slot for the call.
// Layout: engine/NUISystem_CViewport.h (FakeChildren +0x164; the constructor at 0x0054EA00 clears it).
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE   // 0x00486024 is called out of line
#include "engine/NUISystem_CViewport.h"

void NUISystem::CViewport::AddFakeChild(CComponent* child)
{
    FakeChildren.push_back(child);
    child->SetParentViewport(this);
}
