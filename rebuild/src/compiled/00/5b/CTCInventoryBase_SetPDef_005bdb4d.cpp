// NInventory::CTCInventoryBase::SetPDef(long globalDefIndex) -- remembers the definition's global index and resolves the inventory definition pointer through the game definition manager
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BDB4D, length 27 bytes.
// Callees: CTCBase::GetDefinitionManager() const 0x006869D0, CDefinitionManager::GetDef<CInventoryDef>(long,
//          CDefPointer<const CInventoryDef>*) const 0x0048591C.
// Catalog label "CTCInGameMenu::SetPDef" is propagated (same bytes, other offsets): the body sits among
// the NInventory::CTCInventoryBase methods (GetCategoryName 0x005BDAC5, GetCategoryNameWithIndex 0x005BDB68), is
// called from ten inventory-flavoured components, and matches Ego_r ?SetPDef@NInventory::CTCInventoryBase@NInventory@@IAEXJ@Z.
// No engine header for NInventory::CTCInventoryBase: PDB PDef (CDefPointer<const CInventoryDef>) +0x70 and
// GlobalDefIndex +0x74 sit 8 bytes lower in retail (+0x68 / +0x6c: the two vectors ahead of them are
// 12-byte retail vectors).
// Shape: identical to CTCInGameMenu::SetPDef (0x0047D5F2): arguments pushed before the
// GetDefinitionManager call, the index store scheduled before the call, `call ; ret 4`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005bdb4d (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetPDef@CTCInventoryBase@NInventory@@IAEXJ@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ONCREATE
#define FABLE_RETAIL_CTCINVENTORYBASE_PDEF
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESTRING
#include "engine/NInventory_CTCInventoryBase.h"
#include "engine/CInventoryDef.h"
#include "engine/CGameDefinitionManager.h"

#pragma optimize("s", on)
void NInventory::CTCInventoryBase::SetPDef(long index)
{
    GlobalDefIndex = index;
    GetDefinitionManager().GetDef(index, &PDef);
}
