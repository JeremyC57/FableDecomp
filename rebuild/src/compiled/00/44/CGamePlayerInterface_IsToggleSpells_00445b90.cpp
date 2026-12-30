// CGamePlayerInterface::IsToggleSpells() const -- the controls definition's ToggleSpells flag (CControlsDef +0x49 through PControlsDef +0x7a0)
// Leaf: ?IsToggleSpells@CGamePlayerInterface@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00445B90, 10 bytes. Sibling: 0x00445BA0 (ToggleSneak, +0x4a).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32                  // engine/CControlsDef.h: the def class
#include "engine/CControlsDef.h"
#undef FABLE_RETAIL_CONTROL_SCHEME_PASS32
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_ISTOGGLESPELLS_DECL
#include "engine/CGamePlayerInterface.h"

bool CGamePlayerInterface::IsToggleSpells() const
{
    return ((const CControlsDef*)PControlsDef_Object)->ToggleSpells;
}
