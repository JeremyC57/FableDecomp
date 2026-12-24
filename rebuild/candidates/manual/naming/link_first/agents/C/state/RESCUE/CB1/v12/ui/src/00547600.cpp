// NUISystem::CSwappingStateComponent::CSwappingStateComponent(long owner) -- CChangingStateComponent(owner), the three vtables of this class, the empty SwappingStates vector (three null pointers), then GetDataFromDef()
// Leaf: ??0CSwappingStateComponent@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00547600, 66 bytes. Manifest label "CScrollBarOutside::CScrollBarOutside"
// is propagated; the vtables 0x012485AC / 0x01248584 / 0x0124857C are NUISystem::CSwappingStateComponent
// (rtti-vtables.tsv).
// Callees: NUISystem::CChangingStateComponent::CChangingStateComponent(long) @ 0x0052CC50, GetDataFromDef
// @ 0x00547500 (on `this`, in the body; manifest "CList::GetDataFromDef" is propagated).
//
// Shape: base constructor, `xor eax,eax`, the three vtable stores, the vector's inline constructor, then
// the body call. The vector is STLport: _M_start/_M_finish are plain initialisers of _Vector_base and the
// end pointer is the _STLP_alloc_proxy member object built from (allocator, 0) -- that member constructor
// is what puts `mov ecx,esi` between the second and third zero store (a three-pointer vector with one
// init list, with or without the defaulted allocator argument, schedules `mov ecx,esi` before all three).
// Retail layout = Ego_r.pdb minus 0x30: SwappingStates (vector<pair<unsigned long, float>>; the retail
// vector is three pointers, the PDB's 16 bytes) +0x15C, LastSwapTime +0x168, Seed +0x16C.
#define FABLE_RETAIL_CSWAPPINGSTATECOMPONENT_MEMBERS
#define FABLE_RETAIL_CSWAPPINGSTATECOMPONENT_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CSwappingStateComponent.h"
namespace NUISystem {
// inline here, so that the deleting destructor of this unit expands it as 0x00547AB0 does
FABLE_FORCEINLINE CSwappingStateComponent::~CSwappingStateComponent()
{
}

// not part of the retail body: the expanded destructor stores the class tables, and with them VC7.1 writes the deleting destructor and its thunks

CSwappingStateComponent::CSwappingStateComponent(long def)
    : CChangingStateComponent(def)
{
    GetDataFromDef();
}
}
