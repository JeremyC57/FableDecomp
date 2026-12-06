// NUISystem::CComponent::AddChildFront(CCountedPointer<CComponent>&) -- insert a child at the front of the children vector
// Leaf: ?AddChildFront@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z
// Retail 0x00533BA0, 26 bytes, ret 4. CComponent vftable slot 61 (Ego_r + FableWin). Children (+0xB0) insert(begin(), child).
// PRIORITY def20 (DEF19): was a row-local model (the counted pointer spelled as a struct, AAU); now the shared
// engine/NUISystem_CComponent.h. FABLE_RETAIL_STLP_VECTOR_INSERT_OUTOFLINE: retail calls vector<CCountedPointer<CComponent> >::insert
//   0x00535B10 out of line (the visible body would add a 248-byte NEQ copy of it).
#define FABLE_RETAIL_STLP_VECTOR_INSERT_OUTOFLINE
#include "engine/NUISystem_CComponent.h"
void NUISystem::CComponent::AddChildFront(CCountedPointer<NUISystem::CComponent>& child)
{
    Children.insert(Children.begin(), child);
}
