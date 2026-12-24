// NUISystem::CMouseCursor::`scalar deleting destructor'(unsigned int flags) -- the three vtables of this class, the cursor removed from the front-end manager's observers (GetInstance @ 0x0041E5F2, slot 5 with the CObserver sub-object at +4), the manager's cursor pointer (+0xb8) cleared, CSprite::~CSprite (0x0041AB40), then free for flag bit 0
// Leaf: ??_GCMouseCursor@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055C8D0, length 96 bytes.
// Shape: `this` in esi, the observer sub-object in edi, `ret 4`.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CMANAGER_MOUSECURSOR
#define FABLE_RETAIL_CMOUSECURSOR_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CMouseCursor.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
FABLE_FORCEINLINE CMouseCursor::~CMouseCursor()
{
    CManager::GetInstance()->RemoveObserver(this);
    CManager::GetInstance()->SetMouseCursor(0);
}

// Scaffolding: DestroyOne destroys one object by name, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The destructor is
// inline here and gives no strong copy.
namespace {
void DestroyOne(CMouseCursor* component)
{
    component->CMouseCursor::~CMouseCursor();
}
}
}
