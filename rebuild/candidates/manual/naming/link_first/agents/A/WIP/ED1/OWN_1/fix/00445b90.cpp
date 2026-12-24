// Leaf: ?IsToggleSpells@CGamePlayerInterface@@QBE_NXZ
// CGamePlayerInterface::IsToggleSpells() const -- the controls definition's ToggleSpells flag (CControlsDef +0x49 through PControlsDef +0x7a0)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00445B90, 10 bytes. Its neighbours 0x00445BA0 / 0x00445BB0 / 0x00445BC0 read the flags at +0x4a, +0x4c and +0x4d the same way.
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_ISTOGGLESPELLS_DECL
#include "engine/CGamePlayerInterface.h"
class CControlsDef { public:                             // retail layout, as in the neighbour rows
    unsigned char _base[0x3c];                           // CDefClassBase
    void*         Controls[3];                           // +0x3c vector<CActionInputControl>
    bool          ToggleZTarget;                         // +0x48
    bool          ToggleSpells;                          // +0x49
};

bool CGamePlayerInterface::IsToggleSpells() const
{
    return reinterpret_cast<const CControlsDef*>(PControlsDef_Object)->ToggleSpells;
}
