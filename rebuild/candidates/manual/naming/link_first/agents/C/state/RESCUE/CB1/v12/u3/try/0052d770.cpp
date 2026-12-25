// NUISystem::CChangingStateComponent::`scalar deleting destructor'(unsigned int) -- stores the class's three vtables, destroys the StatesToDo list, runs
//   ~CComponent, frees for flag bit 0.
// Leaf: ??_GCChangingStateComponent@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe 0x0052D770, 63 bytes; NUISystem::CChangingStateComponent vtable 0x01245DE4 slot 0 (rtti-vtables.tsv). The manifest label
//   "CThingTrackNode::`vector_deleting_destructor'" is propagated.
// Vtables: 0x01245DE4 (+0x00, primary), 0x01245DBC (+0x04, nine slots), 0x01245DB4 (+0x18, one slot); CComponent has the same three (0x0124608C/64/5C).
// Callees: the StatesToDo list destructor 0x0052D5C0 (out of line), NUISystem::CComponent::~CComponent 0x00532D90, operator delete 0x00BFE9BC.
// Retail layout: StatesToDo at +0x13c (Ego_r.pdb +0x164: the retail CComponent is 0x134 bytes, its containers narrower).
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
