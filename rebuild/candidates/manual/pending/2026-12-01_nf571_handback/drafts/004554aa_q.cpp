#pragma optimize("s",on)
// Leaf: ?CInventoryDef_scalar_deleting_destructor@@YIPAXPAVCInventoryDef@@HI@Z
// NF571 probe (2026-12-01; one-binder closure): the destructor call binds Ego_r.pdb / FableWin.pdb ??1CInventoryDef@@UAE@XZ (0x004554C6, the
//   target's self) through a qualified (non-virtual) explicit call on a row-local CInventoryDef that declares only its public virtual
//   destructor (no engine header models CInventoryDef; no data member is read); was the free stand-in ?CInventoryDef_dtor@@YIXPAVCInventoryDef@@@Z.
class CInventoryDef { public: virtual ~CInventoryDef(); };

void* __fastcall CInventoryDef_scalar_deleting_destructor(CInventoryDef* def, int, unsigned int flags)
{
    def->CInventoryDef::~CInventoryDef();
    if (flags & 1)
        operator delete((void*)def);
    return def;
}
