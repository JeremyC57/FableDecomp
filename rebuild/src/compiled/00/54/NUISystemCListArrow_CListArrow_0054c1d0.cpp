// NUISystem::CListArrow::CListArrow(long defIndex) -- construct from a def index: the base constructor with it, then the class's own three vptrs
// Leaf: ??0CListArrow@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0054C1D0, 39 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity (proven): NUISystem::CListArrow::CListArrow(long defIndex); evidence: CManager::CreateComponent(long) 0x0041D21B constructs it with its def index; the stored vtables 0x01248F94 / 0x01248F6C / 0x01248F64 are CListArrow's (RTTI: CListArrow -> CSprite -> CChangingStateComponent -> CComponent), the base call is CSprite(long) 0x0041B800 (which stores CSprite's vtables 0x0122F5D4..).
// Label: the manifest's "CComponentContainer" is propagated (family J097: five 39-byte forwarding constructors of different
//   component classes; retail has no identical-code folding).
// Callees: NUISystem::CSprite::CSprite(long) 0x0041B800.
// Shape: the base constructor, then the class's three vptrs (primary +0, CObserver +4, CActionParam +0x18); the class adds
//   no members.
// Layout: retail RTTI bases CUIInterface @0, CObserver @4 (vptr, the 12-byte STLport EventsToObserve set, PreventObservation:
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CLISTARROW_OVERRIDES
#include "engine/NUISystem_CListArrow.h"
namespace NUISystem {
// its own body is nowhere in Fable.exe: the deleting destructor 0x0054C360 expands it
inline CListArrow::~CListArrow()
{
}

CListArrow::CListArrow(long def)
    : CSprite(def)
{
}
}
