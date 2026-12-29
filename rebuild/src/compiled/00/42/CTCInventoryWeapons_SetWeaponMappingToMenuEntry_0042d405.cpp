// CTCInventoryWeapons::SetWeaponMappingToMenuEntry(NUISystem::CComponent*, long) -- records which inventory item a menu entry stands for
// Retail: Fable.exe @ 0x0042D405, 25 bytes, `ret 8`; Ego_r.pdb ?SetWeaponMappingToMenuEntry@CTCInventoryWeapons@@QAEXPAVCComponent@NUISystem@@J@Z.
// `map[entry] = item` through the out-of-line std::map<NUISystem::CComponent*, long>::operator[] 0x0042D1B7 on this+0x170.
// Catalog label CTCInventoryClothing::SetClothingMappingToMenuEntry is wrong: the caller at 0x005CB0C7 is
// CTCInventoryWeapons::RefreshWeaponDescriptions, and the sibling at 0x0042D41E (map at +0x160) is the clothing one.
// Layout: retail WeaponMenuItemMap +0x170 (Ego_r.pdb +0x18c; the STLport containers before it are smaller).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0042d405 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetWeaponMappingToMenuEntry@CTCInventoryWeapons@@QAEXPAVCComponent@NUISystem@@J@Z
// Flags: /O2 /Oy /W3
// Size mode: 0x0042D405 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#include "engine/CTCInventoryWeapons.h"

void CTCInventoryWeapons::SetWeaponMappingToMenuEntry(NUISystem::CComponent* entry, long itemDefIndex)
{
    WeaponMenuItemMap[entry] = itemDefIndex;
}
