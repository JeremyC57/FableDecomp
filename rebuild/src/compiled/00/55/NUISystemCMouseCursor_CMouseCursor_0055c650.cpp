// NUISystem::CMouseCursor::CMouseCursor(long def) -- the CSprite base (0x0041B800 with the def), the three vtables of this class (0x0124C22C at +0, 0x0124C208 at +4, 0x0124C200 at +0x18), then the cursor registers itself as an observer with the front-end manager (GetInstance @ 0x0041E5F2, its slot 2 with the CObserver sub-object at +4), observes event 0x19 (CObserver::ObserveEvent @ 0x0052DA20) and stores itself as the manager's cursor (+0xb8)
// Leaf: ??0CMouseCursor@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055C650, length 76 bytes.
// Vtables from rtti-vtables.tsv. Shape: `this` in esi, the observer sub-object in edi, `ret 4`.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CMANAGER_MOUSECURSOR
#define FABLE_RETAIL_CMOUSECURSOR_OVERRIDES
#include "engine/NUISystem_CMouseCursor.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
// 0x0055C510, a thin row of this file: the deleting destructor expands it, so every unit that writes the class's tables needs the body.
CMouseCursor::~CMouseCursor()
{
    CManager::GetInstance()->RemoveObserver(this);
    CManager::GetInstance()->SetMouseCursor(0);
}

CMouseCursor::CMouseCursor(long def)
    : CSprite(def)
{
    CManager::GetInstance()->AddObserver(this);
    ObserveEvent(static_cast<EEvent>(0x19));
    CManager::GetInstance()->SetMouseCursor(this);
}
}
