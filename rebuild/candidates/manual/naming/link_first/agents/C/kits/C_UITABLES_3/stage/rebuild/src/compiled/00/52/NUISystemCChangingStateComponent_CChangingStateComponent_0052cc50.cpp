// NUISystem::CChangingStateComponent::CChangingStateComponent(long owner) -- CComponent(owner), the three vtables of this class (primary, +4, +0x18),
//   then the state list at +0x13c: one self-linked sentinel node.
// Leaf: ??0CChangingStateComponent@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0052CC50, length 68 bytes.
// Callees: NUISystem::CComponent::CComponent(long) @ 0x005334A0, malloc @ 0x00BFEA0E (0xc-byte sentinel node; `add esp,4` after it). Vtables 0x01245DE4
//   / 0x01245DBC / 0x01245DB4 (rtti-vtables.tsv: NUISystem::CChangingStateComponent): the class overrides virtuals of its primary base and of the two
//   interface bases at +4 and +0x18, so its constructor stores three vtables right after the base constructor returns. The chunk label
//   "CDraggableInto::CDraggableInto" names the third body of the three; the other two are its ancestors (rtti-vtables.tsv).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#include "engine/NUISystem_CChangingStateComponent.h"
namespace NUISystem {
// the deleting destructor 0x0052D770 expands it
inline CChangingStateComponent::~CChangingStateComponent()
{
}

CChangingStateComponent::CChangingStateComponent(long def)
    : CComponent(def)
{
}
}
