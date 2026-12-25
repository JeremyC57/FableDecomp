// NUISystem::CChangingStateComponent::CChangingStateComponent(const CChangingStateComponent& other) -- copy constructor: copies the CComponent base and
//   starts an empty StatesToDo list.
// Leaf: ??0CChangingStateComponent@NUISystem@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052CCA0, 70 bytes, `ret 4`, no EH frame.
// Callees: CComponent::CComponent(const CComponent&) 0x00533720; malloc 0x00BFEA0E (the STLport list header node, 0x0C).
// Layout: retail CComponent is 0x134 bytes (landed 0x00533720: CUIInterface +0, CObserver +4 (0x14), CActionParam +0x18); Ego_r.pdb
//   CChangingStateComponent then has StatesBeingDone / StatesDone and the list<EChangingStateComponentState> StatesToDo (retail 4-byte STLport list at
//   +0x13C, PDB +0x164). Only the base and the list are constructed: the user copy constructor leaves the remaining members uninitialised (GetDataFromDef
//   in the base copy constructor fills the component from its def).
// Shape: STLport 4.6 `_List_base()`: `_M_node(0)` (the `mov [esi+13Ch],0` dead store before the call), then a LOCAL node self-linked before it is stored
//   (as landed 0x00533720).
#define FABLE_RETAIL_CCHANGINGSTATECOMPONENT_COPY_CTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_COPY_CTOR
#include "engine/NUISystem_CChangingStateComponent.h"
namespace NUISystem {
// the deleting destructor 0x0052D770 expands it
inline CChangingStateComponent::~CChangingStateComponent()
{
}

CChangingStateComponent::CChangingStateComponent(const CChangingStateComponent& other)
    : CComponent(other)
{
}
}
