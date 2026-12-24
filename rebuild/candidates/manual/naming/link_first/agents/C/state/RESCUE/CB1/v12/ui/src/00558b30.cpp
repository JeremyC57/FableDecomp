// NUISystem::CKeyRedefiner::`scalar deleting destructor'(unsigned int flags) -- destroy a key-redefiner control (drop it as the selected redefiner, destroy its list member, then the CClickable base) and free it when bit 0 is set
// Leaf: ??_GCKeyRedefiner@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00558B30, length 81 bytes (`ret 4`). Vtable slot 0 of NUISystem::CKeyRedefiner
// (0x0124ADBC, rtti-vtables.tsv); the adjustor thunks 0x00558B10 (vtable 0x0124AD98) and 0x00558B20 (0x0124AD90) jump here.
// Callees: ~_List_base<EGameAction> @ 0x00558AA0 for the member Keys (frees every node, relinks and frees the head), CClickable::~CClickable
// @ 0x0055B760 (stores CClickable's vtables 0x0124BD2C/..08/..00), operator delete @ 0x00BFE9BC.
// Label correction: the manifest calls this a CRedefinerList `vector_deleting_destructor' (propagated); its vtables are
// NUISystem::CKeyRedefiner's. The selected-redefiner global 0x013B8AC8 is the one the landed CKeyRedefiner::CancelSelection
// @ 0x00557BD0 clears.
// Layout: CClickable carries the three vptrs (+0x00, +0x04, +0x18); the list member sits at +0x19c.
// Shape: the derived vtable stores, the body `if (s_pSelected == this) s_pSelected = 0;` (global on the left), the member
// destructor (`lea ecx,[esi+19Ch]`), the base destructor, then the flag-tested delete.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_CKEYREDEFINER_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CKeyRedefiner.h"
namespace NUISystem {
FABLE_FORCEINLINE CKeyRedefiner::~CKeyRedefiner()
{
    if (g_pSelectedKeyRedefiner == this)
        g_pSelectedKeyRedefiner = 0;
}

// Scaffolding: DestroyOne destroys one object by name, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The destructor is
// inline here and gives no strong copy.
namespace {
void DestroyOne(CKeyRedefiner* component)
{
    component->CKeyRedefiner::~CKeyRedefiner();
}
}
}
