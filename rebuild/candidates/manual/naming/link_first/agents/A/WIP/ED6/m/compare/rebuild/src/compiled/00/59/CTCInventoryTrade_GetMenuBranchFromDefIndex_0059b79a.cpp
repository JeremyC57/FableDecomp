// CTCInventoryTrade::GetMenuBranchFromDefIndex(long defIndex, CMenuTree* menu, long* type) -- picks the trade menu branch for an item def by its inventory category and reports the tab type (1 weapons, 0 clothing, 2 other)
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059B79A, 897 bytes, size-optimised TU (`leave`, `or esi,-1`, `and [ecx],0`).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, CGameDefinitionManager::Get @ 0x0044C6B0,
// CDefinitionManager::GetDefGlobalIndexFromName @ 0x009AD410, CCharString::~CCharString @ 0x0099EAE0,
// GetInventoryCategory @ 0x005D97B0, CTCInventoryItem::GetUIInventoryCategory @ 0x005D96F0, and the menu's virtual slot +0x0C
// (branch lookup by name, CCharString by value, the callee destroys it).
// Shape: the same twelve-name lookup and flat else-if chain as GetTypeFromDefIndexPC @ 0x0059C447; every arm fetches
// one UI_TRADING_MENU_*_ENTRY branch and then stores the tab type. The by-value CCharString is built straight in its
// argument slot (`push ecx ; mov ecx,esp`) only because CCharString declares its copy constructor; without it VC builds
// a frame temporary and pushes its word. The 4 and "else" arms share OTHERS, which VC7.1 cross-jumps.
// The PC twin @ 0x0059C0C6 is byte-identical apart from the PC_TRADING_MENU_* literals.
// Name fix (agentNF6 2026-11-10): CTCInventoryItem::GetInventoryCategory 0x005D97B0 is the static ?GetInventoryCategory@CTCInventoryItem@@SIJJ@Z (Ego_r.pdb / FableWin.pdb), was a free GetInventoryCategory.
// Name fix (agentNF54, e196): the local CCharString / CDefinitionManager / CGameDefinitionManager / CTCInventoryItem models and the
//   free GetInventoryTabState stand-in are gone: fable_string.h, engine/CGameDefinitionManager.h and engine/CTCInventoryItem.h
//   (FABLE_RETAIL_CTCINVENTORYITEM_CATEGORY: the static __fastcall def accessors) supply them. 0x005D96F0 is
//   ?GetUIInventoryCategory@CTCInventoryItem@@SI?AW4EUIInventoryCategory@@J@Z (Ego_r.pdb 0x0055A650 + FableWin.pdb 0x01E02250), its result
//   compared with the EUIInventoryCategory enumerators (both PDBs: TROPHIES 0 .. OTHER 4).
// Leaf: ?GetMenuBranchFromDefIndex@CTCInventoryTrade@@AAEPAVCComponent@NUISystem@@JPAV23@AAW4EItem_Menu_Type@1@@Z
// Option S unit (NF556, 2026-11-30; R496-1 / R505-4, NF547-1): this function's one body lives in its retail TU-mates. Four landed
//   CTCInventoryTrade rows already define ?GetMenuBranchFromDefIndex@CTCInventoryTrade@@AAEPAVCComponent@NUISystem@@JPAV23@AAW4EItem_Menu_Type@1@@Z
//   strong as a same-TU body (0x005A04F7 ConstructNormalShopList, 0x005A3734, 0x005AECC0, 0x005AF64E), and every one of those copies
//   reads EQ at this address (pk_all --addrs, 897 bytes, leaf=y): a standalone strong self here would be a fifth strong definition
//   (NF530-6). This row includes the first of them, 0x005A04F7, with no code of its own. Before the unit it defined the row-local
//   CMenuTree / CMenuBranch / long* stand-in spelling ?GetMenuBranchFromDefIndex@CTCInventoryTrade@@QAEPAUCMenuBranch@@JPAUCMenuTree@@PAJ@Z.
#include "../src/compiled/00/5a/CTCInventoryTrade_ConstructNormalShopList_005a04f7.cpp"
