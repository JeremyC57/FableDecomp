// NUISystem::CChangingStateComponent::~CChangingStateComponent() -- store the class's three vtables, destroy the StatesToDo list, then run ~CComponent.
// Leaf: ??1CChangingStateComponent@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052CCF0, 42 bytes, thiscall, tail `jmp` to ~CComponent.
// Identity (proven): it stores the three CChangingStateComponent vtables 0x01245DE4 (+0x00), 0x01245DBC (+0x04), 0x01245DB4 (+0x18) (RTTI
//   .?AVCChangingStateComponent@NUISystem@@ over CComponent : CUIInterface, CObserver +4, CActionParam +0x18); the class's own ??_G 0x0052D770 (slot 0)
//   expands the same body; 32 callers are derived-class destructors. Ego_r.pdb / FableWin.pdb: ??1CChangingStateComponent@NUISystem@@UAE@XZ . The
//   catalog's "CTCIdleScheduler::Clear" is propagated.
// Callees: std::_List_base<EChangingStateComponentState>::~_List_base 0x0052D5C0 (StatesToDo +0x13C; clear() inlined, free 0x00BFEA14),
//   NUISystem::CComponent::~CComponent 0x00532D90.
// Layout: retail CComponent is 0x134 bytes (its STLport containers are narrower than Ego_r's); StatesBeingDone +0x134, StatesDone +0x138, StatesToDo
//   +0x13C (one-word STLport list).
// Shape: user-declared inline virtual dtor (stores all three vtables), as the landed ??_G 0x0052D770.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#include "engine/NUISystem_CChangingStateComponent.h"
namespace NUISystem {
inline CChangingStateComponent::~CChangingStateComponent()
{
}

// not part of the retail body: the expanded destructor stores the class tables, and with them VC7.1 writes the deleting destructor and its thunks
void DestroyOne(CChangingStateComponent* component)
{
    component->CChangingStateComponent::~CChangingStateComponent();
}
}
