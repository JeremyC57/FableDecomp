// NUISystem::CDynamicList::`scalar deleting destructor'(unsigned int) -- destructor inlined: the three vtables, the ScrollingChildren vector's storage freed, then the CChangingStateComponent base destructor; frees `this` when bit 0 of the flags is set
// Leaf: ??_GCDynamicList@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00541870, length 71 bytes.
// Callees: free @ 0x00BFEA14 (the vector storage), NUISystem::CChangingStateComponent::~CChangingStateComponent()
//          @ 0x0052CCF0, operator delete @ 0x00BFE9BC.
// Vtables 0x01246E44 / 0x01246E20 / 0x01246E18 = NUISystem::CDynamicList (rtti-vtables.tsv; this body
// is slot 0 of the primary one). Layout: PDB CDynamicList members 0x30 lower in the shipped build
// (the landed Initialise 0x00540DF0 pins BInitialised at +0x15c): BInitialised +0x15c,
// PositionOffset +0x160, TopIndex +0x168, SelectionIndex +0x16c, NumVisible +0x170,
// ScrollingChildren (12-byte retail vector) +0x174.
// Shape: `??_G` with the destructor inlined; the vtable
// stores come first, the vector member's inline destructor frees its block under a null test
// (`push eax ; call free ; add esp,4`), the base destructor runs out of line.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CDYNAMICLIST_MEMBERS
#define FABLE_RETAIL_CDYNAMICLIST_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CDynamicList.h"
namespace NUISystem {
FABLE_FORCEINLINE CDynamicList::~CDynamicList()
{
}

// Scaffolding: DestroyOne destroys one object by name, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The destructor is
// inline here and gives no strong copy.
namespace {
void DestroyOne(CDynamicList* component)
{
    component->CDynamicList::~CDynamicList();
}
}
}
