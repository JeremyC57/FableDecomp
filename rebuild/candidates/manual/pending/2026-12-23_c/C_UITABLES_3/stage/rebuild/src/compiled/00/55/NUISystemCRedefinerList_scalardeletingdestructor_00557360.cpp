// NUISystem::CRedefinerList::`scalar deleting destructor'(unsigned int flags) -- destroy the key-redefinition list (forget it as the active list, then
//   the scrollable-list destructor) and free it when bit 0 is set.
// Leaf: ??_GCRedefinerList@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00557360, length 70 bytes (`ret 4`). Vtable slot 0 of NUISystem::CRedefinerList (0x0124A994); the adjustor
//   thunks 0x00557340 (`sub ecx,4`, vtable 0x0124A970) and 0x00557350 (vtable 0x0124A968) jump here.
// Callees: CScrollableList::~CScrollableList @ 0x00555390, operator delete @ 0x00BFE9BC.
// Shape: the implicit `??_G` around an out-of-line-callable destructor whose body is `if (PRedefinerList == this) PRedefinerList = 0;` (`cmp
//   [global],esi`: the global on the left), followed by the base destructor call; the vtable stores precede the body.
#define FABLE_RETAIL_CREDEFINERLIST_OVERRIDES
#define FABLE_RETAIL_CREDEFINERLIST_PREDEFINERLIST
#include "engine/NUISystem_CRedefinerList.h"
namespace NUISystem {
inline CRedefinerList::~CRedefinerList()
{
    if (PRedefinerList == this)
        PRedefinerList = 0;
}

// not part of the retail body: the expanded destructor stores the class tables, and with them VC7.1 writes the deleting destructor and its thunks
void DestroyOne(CRedefinerList* component)
{
    component->CRedefinerList::~CRedefinerList();
}
}
