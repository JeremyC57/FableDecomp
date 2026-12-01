#pragma optimize("s",on)
// Leaf: ?CInventoryDef_scalar_deleting_destructor@@YIPAXPAVCInventoryDef@@HI@Z
// NF571 overlay probe (F571-5): the destructor call binds Ego_r.pdb / FableWin.pdb ??1CInventoryDef@@UAE@XZ (0x004554C6, the target's self)
//   through a qualified (non-virtual) explicit call on engine/CInventoryDef.h's class with the declaration-only virtual destructor opt-in;
//   was the free stand-in ?CInventoryDef_dtor@@YIXPAVCInventoryDef@@@Z.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINVENTORYDEF_DTOR_DECL
#include "engine/CInventoryDef.h"

void* __fastcall CInventoryDef_scalar_deleting_destructor(CInventoryDef* def, int, unsigned int flags)
{
    def->CInventoryDef::~CInventoryDef();
    if (flags & 1)
        operator delete((void*)def);
    return def;
}
