// [thunk] NUISystem::CDraggableInto::`vector deleting destructor' `adjustor{24}'(unsigned int) -- secondary-vtable (+0x18) entry: this -= 0x18, jump to the deleting destructor 0x00559040
// Leaf: ??_ECDraggableInto@NUISystem@@WBI@AEPAXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00559030, 8 bytes: `sub ecx,0x18 ; jmp 0x00559040'. Slot 0 of NUISystem::CDraggableInto's vtable 0x0124B2A8
//   (rtti-vtables.tsv; the catalog's "vfunc_0"). Compiler-generated adjustor thunk: the class's virtual destructor overrides the
//   destructor of the base whose vptr sits at +0x18, so that base's vtable gets a thunk that rebases `this' to the full object and
//   tail-jumps to NUISystem::CDraggableInto::`scalar deleting destructor' 0x00559040 (landed, slot 0 of the primary vtable 0x0124B2D4).
//   Thunks are not in the PDB name sets (no symbol records); the spelling is VC7.1's own: the vtable entry is the weak ??_E alias of the ??_G, so the thunk is ??_E...W<adj>AE and jumps to ??_E (resolved to ??_G 0x00559040; no delete[] of the class exists, so no vector form).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_NUISYSTEM_CACTION_SIZE_BODIES
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDRAGGABLEINTO_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CDraggableInto.h"
#include "engine/NUISystem_CountedPointerSizeBodies.h"
namespace NUISystem {
FABLE_FORCEINLINE CDraggableInto::~CDraggableInto()
{
    delete PActions;
}

// Scaffolding: DestroyOne destroys one object by name, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The destructor is
// inline here and gives no strong copy.
namespace {
void DestroyOne(CDraggableInto* component)
{
    component->CDraggableInto::~CDraggableInto();
}
}
}
