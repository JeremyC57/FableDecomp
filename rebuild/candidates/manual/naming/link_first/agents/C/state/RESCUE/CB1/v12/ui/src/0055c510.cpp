// NUISystem::CMouseCursor::~CMouseCursor() -- the three vtables of this class (0x0124C22C at +0, 0x0124C208 at +4, 0x0124C200 at +0x18: the CSprite primary and its two secondary interface bases), the cursor unregistered from the front-end manager (GetInstance @ 0x0041E5F2, virtual slot 5 with the listener base at +4), the manager's cursor word (+0xb8) cleared, then the CSprite destructor (0x0041AB40, a sibling jump)
// Leaf: ??1CMouseCursor@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055C510, length 63 bytes.
// Callees: CManager::GetInstance @ 0x0041E5F2 (`__fastcall`, no arguments; twice), the manager's virtual slot 5 (+0x14), CSprite::~CSprite @ 0x0041AB40. The secondary base at +4 is 0x14 bytes (vptr + 0x10), the one at +0x18 just a vptr: the landed three-vtable shape (0x0053F120). Vtables from rtti-vtables.tsv. Shape: `this` in esi, the +4 base in edi, `ret` through the jump.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CMANAGER_MOUSECURSOR
#define FABLE_RETAIL_CMOUSECURSOR_OVERRIDES
#include "engine/NUISystem_CMouseCursor.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
CMouseCursor::~CMouseCursor()
{
    CManager::GetInstance()->RemoveObserver(this);
    CManager::GetInstance()->SetMouseCursor(0);
}
}
