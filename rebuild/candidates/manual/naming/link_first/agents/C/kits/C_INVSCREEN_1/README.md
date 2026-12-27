# C_INVSCREEN_1: the inventory screens' base, trade and weapons classes write their own class tables, 54 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

54 rows. 21 functions take another name; the others keep theirs and only call by better names. Shared headers: 6 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_INVSCREEN_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x004D3075 | `CTCInventoryTrade * CTCInventoryTrade_Alloc(CThing *)` | `CTCBase * CTCInventoryTrade::Alloc(CThing &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0059EB0C | `CTCInventoryTrade::CTCInventoryTrade(CThing *)` | `CTCInventoryTrade::CTCInventoryTrade(CThing &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005B1C79 | `void ** Allocate_28Byte(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<NUISystem::CComponent *const, std::pair<long, long>>>::_Rb_tree_base<std::pair<NUISystem::CComponent *const, std::pair<long, long>>>(std::...` | STLport; the element type is that of the map members of CTCInventoryTrade in Ego_r.pdb, constructed at 0x005B2706 |
| 0x005B1C9D | `void ** Allocate_24Byte_Variant(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<NUISystem::CComponent *const, NUISystem::CList *>>::_Rb_tree_base<std::pair<NUISystem::CComponent *const, NUISystem::CList *>>(std::alloca...` | STLport; the element type is that of the map members of CTCInventoryTrade in Ego_r.pdb, constructed at 0x005B2724 |
| 0x005B1CC1 | `void ** Allocate_28Byte_Variant(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<NUISystem::CComponent *const, std::pair<CWideString, long>>>::_Rb_tree_base<std::pair<NUISystem::CComponent *const, std::pair<CWideString,...` | STLport; the element type is that of the map members of CTCInventoryTrade in Ego_r.pdb, constructed at 0x005B2E6C |
| 0x005B1CE5 | `void ** Allocate_24Byte_Variant2(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<NUISystem::CComponent *const, NUISystem::CComponent *>>::_Rb_tree_base<std::pair<NUISystem::CComponent *const, NUISystem::CComponent *>>(s...` | STLport; the element type is that of the map members of CTCInventoryTrade in Ego_r.pdb, constructed at 0x005B2747 |
| 0x005B20F5 | `ListNodeOwner_005b20f5 * ListNodeOwner_005b20f5::Render_InitializeNode_28Byte(unsigned ...` | `std::_Rb_tree<NUISystem::CComponent *, std::pair<NUISystem::CComponent *const, std::pair<long, long>>, std::_Select1st<std::pair<NUISystem::CComponent *const, std::pai...` | STLport; the element type is that of the map members of CTCInventoryTrade in Ego_r.pdb, constructed at 0x005B2706 |
| 0x005B2136 | `ListNodeOwner_005b2136 * ListNodeOwner_005b2136::Render_InitializeNode_24Byte_Var(unsig...` | `std::_Rb_tree<NUISystem::CComponent *, std::pair<NUISystem::CComponent *const, NUISystem::CList *>, std::_Select1st<std::pair<NUISystem::CComponent *const, NUISystem::...` | STLport; the element type is that of the map members of CTCInventoryTrade in Ego_r.pdb, constructed at 0x005B2724 |
| 0x005B2177 | `ListNodeOwner_005b2177 * ListNodeOwner_005b2177::Render_InitializeNode_28Byte_Var(unsig...` | `std::_Rb_tree<NUISystem::CComponent *, std::pair<NUISystem::CComponent *const, std::pair<CWideString, long>>, std::_Select1st<std::pair<NUISystem::CComponent *const, s...` | STLport; the element type is that of the map members of CTCInventoryTrade in Ego_r.pdb, constructed at 0x005B2E6C |
| 0x005B21CA | `ListNodeOwner_005b21ca * ListNodeOwner_005b21ca::Render_InitializeNode_24Byte_Var2(unsi...` | `std::_Rb_tree<NUISystem::CComponent *, std::pair<NUISystem::CComponent *const, NUISystem::CComponent *>, std::_Select1st<std::pair<NUISystem::CComponent *const, NUISys...` | STLport; the element type is that of the map members of CTCInventoryTrade in Ego_r.pdb, constructed at 0x005B2747 |
| 0x005B2706 | `std::map_T_005b2706 * std::map_T_005b2706::map(void)` | `std::map<NUISystem::CComponent *, std::pair<long, long>, std::less<NUISystem::CComponent *>>::map<NUISystem::CComponent *, std::pair<long, long>, std::less<NUISystem::...` | FableWin.pdb, Ego_d.pdb |
| 0x005B2724 | `std::map_T_005b2724 * std::map_T_005b2724::map(void)` | `std::map<NUISystem::CComponent *, NUISystem::CList *, std::less<NUISystem::CComponent *>>::map<NUISystem::CComponent *, NUISystem::CList *, std::less<NUISystem::CCompo...` | FableWin.pdb, Ego_d.pdb |
| 0x005B2747 | `std::map_T_005b2747 * std::map_T_005b2747::map(void)` | `std::map<NUISystem::CComponent *, NUISystem::CComponent *, std::less<NUISystem::CComponent *>>::map<NUISystem::CComponent *, NUISystem::CComponent *, std::less<NUISyst...` | FableWin.pdb, Ego_d.pdb |
| 0x005B2E6C | `std::map_T_005b2e6c * std::map_T_005b2e6c::map(void)` | `std::map<NUISystem::CComponent *, std::pair<CWideString, long>, std::less<NUISystem::CComponent *>>::map<NUISystem::CComponent *, std::pair<CWideString, long>, std::le...` | FableWin.pdb, Ego_d.pdb |
| 0x005B320F | `void * CTCInventoryTrade_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCInventoryTrade::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005BC754 | `void CCategory::OnKill(void)` | `void NInventory::CCategory::OnKill(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005BC9C8 | `void CTCInventoryBase_Retail::OnKill(void)` | `void NInventory::CTCInventoryBase::OnKill(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005BD597 | `void CTCInventoryBase_Retail::CloseInventory(void)` | `void NInventory::CTCInventoryBase::CloseInventory(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005BE119 | `bool CTCInventoryBase::GetInventoryShoppingValidity(void)` | `bool NInventory::CTCInventoryBase::GetInventoryShoppingValidity(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005C2D16 | `void * CTCInventoryBase_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * NInventory::CTCInventoryBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005CC512 | `void * CTCInventoryWeapons_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCInventoryWeapons::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00440C40 | `std::vector<CEnginePrimitiveHandle>::~vector<CEnginePrimitiveHandle>(void)` | 0x005C39F0 |
| 0x004DD1C4 | `std::_Rb_tree<NUISystem::CComponent *, std::pair<NUISystem::CComponent *const, long>, std::_Select1st<std::pair<NUISy...` | 0x005C39F0 |
| 0x004DF86C | `std::map<long, long, std::less<long>>::map<long, long, std::less<long>>(void)` | 0x0059EB0C |
| 0x013B8C14 | `CDefPointer<CThingBaseDef const> CTCInventoryItem::MostRecentThingDef` | 0x01229030 |
| 0x013B8C18 | `CDefPointer<CInventoryItemDef const> CTCInventoryItem::MostRecentInventoryItemDef` | 19 rows |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x0121AE20 _static_init -> CTCInventoryItem, 0x0121AE30 _static_init -> CTCInventoryItem, 0x01229030 StaticDestruction -> CTCInventoryItem, 0x01229060 StaticDestruction -> CTCInventoryItem.

**Not a plain rename.** The constructors of CTCInventoryBase (0x005BFF07) and CTCInventoryTrade (0x0059EB0C) and the destructor of CTCInventoryWeapons (0x005C39F0) stood on private copies of their classes with a few empty virtual functions, so the six class tables they write were too short. The three deleting destructors in slot 0 were free functions with made-up names. GetInventoryShoppingValidity (0x005BE119, slot 48) had the class without its namespace and seven local models. CTCInventoryItem keeps the last definition it looked up in two private static variables; the one at 0x013B8C18 had the made-up public name s_CachedItemDef, and the exit destructor of the one at 0x013B8C14 called it s_CachedThingDef. A call through a missing slot would read the bytes behind the table. The kit has 54 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0123A3E0 | `NHeroInformationScreens::CBase` | 4 | 2 | 2 | 4 | 0 | 0x005C39F0 0x005CC512 |
| 0x0125301C | `NHeroInformationScree::6BCBase::::CTCInventoryTrade` | 4 | 1 | 1 | 4 | 0 | 0x0059EB0C 0x005B320F |
| 0x01253034 | `NInvento::6BCTCInventoryBase::::CTCInventoryTrade` | 88 | 1 | 1 | 88 | 0 | 0x0059EB0C 0x005B320F |
| 0x01253DBC | `NInventory::CTCInventoryBase` | 86 | 1 | 0 | 86 | 0 | 0x005BFF07 0x005C2D16 |
| 0x01253FE0 | `NHeroInformationScree::6BCBase::::CTCInventoryWeapons` | 4 | 2 | 2 | 4 | 0 | 0x005C39F0 0x005CC512 |
| 0x01253FF4 | `NInvento::6BCTCInventoryBase::::CTCInventoryWeapons` | 88 | 1 | 0 | 88 | 0 | 0x005C39F0 0x005CC512 |

**Renamed homes.** 21 homes change their name. 13 of the new names are in the PDBs. Not in this spelling in a PDB: 0x005B1C79 0x005B1C9D 0x005B1CC1 0x005B1CE5 0x005B20F5 0x005B2136 0x005B2177 0x005B21CA; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x004D3075 | `?CTCInventoryTrade_Alloc@@YIPAVCTCInventoryTrade@@PAVCThing@@@Z` | `?Alloc@CTCInventoryTrade@@SIPAVCTCBase@@AAVCThing@@@Z` |
| 0x0059EB0C | `??0CTCInventoryTrade@@QAE@PAVCThing@@@Z` | `??0CTCInventoryTrade@@QAE@AAVCThing@@@Z` |
| 0x005B1C79 | `?Allocate_28Byte@@YIPAPAXPAPAXPAX1@Z` | `??0?$_Rb_tree_base@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@1@@Z` |
| 0x005B1C9D | `?Allocate_24Byte_Variant@@YIPAPAXPAPAXPAX1@Z` | `??0?$_Rb_tree_base@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@1@@Z` |
| 0x005B1CC1 | `?Allocate_28Byte_Variant@@YIPAPAXPAPAXPAX1@Z` | `??0?$_Rb_tree_base@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@1@@Z` |
| 0x005B1CE5 | `?Allocate_24Byte_Variant2@@YIPAPAXPAPAXPAX1@Z` | `??0?$_Rb_tree_base@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@1@@Z` |
| 0x005B20F5 | `?Render_InitializeNode_28Byte@ListNodeOwner_005b20f5@@QAEPAU1@KK@Z` | `??0?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@QAE@ABU?$less@PAVCComponent@NUISystem@@@1@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@1@@Z` |
| 0x005B2136 | `?Render_InitializeNode_24Byte_Var@ListNodeOwner_005b2136@@QAEPAU1@KK@Z` | `??0?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@@std@@QAE@ABU?$less@PAVCComponent@NUISystem@@@1@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@1@@Z` |
| 0x005B2177 | `?Render_InitializeNode_28Byte_Var@ListNodeOwner_005b2177@@QAEPAU1@KK@Z` | `??0?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@QAE@ABU?$less@PAVCComponent@NUISystem@@@1@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@1@@Z` |
| 0x005B21CA | `?Render_InitializeNode_24Byte_Var2@ListNodeOwner_005b21ca@@QAEPAU1@KK@Z` | `??0?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@@std@@QAE@ABU?$less@PAVCComponent@NUISystem@@@1@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@1@@Z` |
| 0x005B2706 | `?map@map_T_005b2706@std@@QAEPAU12@XZ` | `??0?$map@PAVCComponent@NUISystem@@U?$pair@JJ@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@QAE@XZ` |
| 0x005B2724 | `?map@map_T_005b2724@std@@QAEPAU12@XZ` | `??0?$map@PAVCComponent@NUISystem@@PAVCList@2@U?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@5@@std@@QAE@XZ` |
| 0x005B2747 | `?map@map_T_005b2747@std@@QAEPAU12@XZ` | `??0?$map@PAVCComponent@NUISystem@@PAV12@U?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@@std@@QAE@XZ` |
| 0x005B2E6C | `?map@map_T_005b2e6c@std@@QAEPAU12@XZ` | `??0?$map@PAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@QAE@XZ` |
| 0x005B320F | `?CTCInventoryTrade_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCInventoryTrade@@UAEPAXI@Z` |
| 0x005BC754 | `?OnKill@CCategory@@QAEXXZ` | `?OnKill@CCategory@NInventory@@QAEXXZ` |
| 0x005BC9C8 | `?OnKill@CTCInventoryBase_Retail@@QAEXXZ` | `?OnKill@CTCInventoryBase@NInventory@@UAEXXZ` |
| 0x005BD597 | `?CloseInventory@CTCInventoryBase_Retail@@QAEXXZ` | `?CloseInventory@CTCInventoryBase@NInventory@@UAEXXZ` |
| 0x005BE119 | `?GetInventoryShoppingValidity@CTCInventoryBase@@QAE_NXZ` | `?GetInventoryShoppingValidity@CTCInventoryBase@NInventory@@UAE_NXZ` |
| 0x005C2D16 | `?CTCInventoryBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCInventoryBase@NInventory@@UAEPAXI@Z` |
| 0x005CC512 | `?CTCInventoryWeapons_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCInventoryWeapons@@UAEPAXI@Z` |

**Callees and data under their right names.** The rows of the kit reach these addresses by another name than before.

| Address | Name before | Name now | Rows |
|---|---|---|---|
| 0x00440C40 | `??1CRetailHandleVector@@QAE@XZ` | `??1?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAE@XZ` | 0x005C39F0 |
| 0x004DD1C4 | `??1CClothingItemMap@@QAE@XZ` | `??1?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@J@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@@std@@QAE@XZ` | 0x005C39F0 |
| 0x004DF86C | `??0CLongLongMap@@QAE@XZ` | `??0?$map@JJU?$less@J@std@@V?$allocator@U?$pair@$$CBJJ@std@@@2@@std@@QAE@XZ` | 0x0059EB0C |
| 0x0059EB0C | `??0CTCInventoryTrade@@QAE@PAVCThing@@@Z` | `??0CTCInventoryTrade@@QAE@AAVCThing@@@Z` | 0x004D3075 |
| 0x005B1C79 | `?ListNode_AllocateNode_005b20f5@@YGXK@Z` | `??0?$_Rb_tree_base@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@1@@Z` | 0x005B20F5 |
| 0x005B1C9D | `?ListNode_AllocateNode_005b2136@@YGXK@Z` | `??0?$_Rb_tree_base@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@1@@Z` | 0x005B2136 |
| 0x005B1CC1 | `?ListNode_AllocateNode_005b2177@@YGXK@Z` | `??0?$_Rb_tree_base@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@1@@Z` | 0x005B2177 |
| 0x005B1CE5 | `?ListNode_AllocateNode_005b21ca@@YGXK@Z` | `??0?$_Rb_tree_base@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@1@@Z` | 0x005B21CA |
| 0x005B20F5 | `?_Rb_tree_005b20f5@map_T_005b2706@std@@QAEXPAD0@Z` | `??0?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@QAE@ABU?$less@PAVCComponent@NUISystem@@@1@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@1@@Z` | 0x005B2706 |
| 0x005B2136 | `?_Rb_tree_005b2136@map_T_005b2724@std@@QAEXPAD0@Z` | `??0?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@@std@@QAE@ABU?$less@PAVCComponent@NUISystem@@@1@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@1@@Z` | 0x005B2724 |
| 0x005B2177 | `?_Rb_tree_005b2177@map_T_005b2e6c@std@@QAEXPAD0@Z` | `??0?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@QAE@ABU?$less@PAVCComponent@NUISystem@@@1@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@1@@Z` | 0x005B2E6C |
| 0x005B21CA | `?_Rb_tree_005b21ca@map_T_005b2747@std@@QAEXPAD0@Z` | `??0?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@@std@@QAE@ABU?$less@PAVCComponent@NUISystem@@@1@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@1@@Z` | 0x005B2747 |
| 0x005B2706 | `??0CComponentPairMap@@QAE@XZ` | `??0?$map@PAVCComponent@NUISystem@@U?$pair@JJ@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@QAE@XZ` | 0x0059EB0C |
| 0x005B2724 | `??0CComponentListMap@@QAE@XZ` | `??0?$map@PAVCComponent@NUISystem@@PAVCList@2@U?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@5@@std@@QAE@XZ` | 0x0059EB0C |
| 0x005B2747 | `??0CComponentMap@@QAE@XZ` | `??0?$map@PAVCComponent@NUISystem@@PAV12@U?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@@std@@QAE@XZ` | 0x0059EB0C |
| 0x005B2E6C | `??0CComponentStringMap@@QAE@XZ` | `??0?$map@PAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@QAE@XZ` | 0x0059EB0C |
| 0x013B8C14 | `?s_CachedThingDef@CTCInventoryItem@@2V?$CDefPointer@$$CBVCThingBaseDef@@@@A` | `?MostRecentThingDef@CTCInventoryItem@@0V?$CDefPointer@$$CBVCThingBaseDef@@@@A` | 0x01229030 |
| 0x013B8C18 | `?s_CachedItemDef@CTCInventoryItem@@2V?$CDefPointer@$$CBVCInventoryItemDef@@@@A` | `?MostRecentInventoryItemDef@CTCInventoryItem@@0V?$CDefPointer@$$CBVCInventoryItemDef@@@@A` | 19 rows |

**Deleting destructors.** 3 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x005B320F 0x005C2D16 0x005CC512. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x004D3075 | CTCInventoryTrade | none |
| 0x0059EB0C | CBase CComponentListMap CComponentMap CComponentPairMap CComponentStringMap CLongLongMap CPrimitiveHandleVector CTCInventoryBase CTCInventoryTrade CWideString SAllocator _List_base allocator list | none |
| 0x005B20F5 | ListNodeEntry ListNodeOwner_005b20f5 | none |
| 0x005B2136 | ListNodeEntry ListNodeOwner_005b2136 | none |
| 0x005B2177 | ListNodeEntry ListNodeOwner_005b2177 | none |
| 0x005B21CA | ListNodeEntry ListNodeOwner_005b21ca | none |
| 0x005B2706 | map_T_005b2706 | none |
| 0x005B2724 | map_T_005b2724 | none |
| 0x005B2747 | map_T_005b2747 | none |
| 0x005B2E6C | map_T_005b2e6c | none |
| 0x005B320F | CTCInventoryTrade | none |
| 0x005BC754 | CCategory CItem CItemVector | none |
| 0x005BC9C8 | CCategory CCategoryVector CItem CItemVector CTCInventoryBase_Retail | none |
| 0x005BD597 | CCategoryVector CCategory_Retail CPlayerGui CTBaseSingletonNoDefaultAlloc CTCInventoryBase_Retail | none |
| 0x005BE119 | C2DVector CPlayer CTCBase CTCFacing CTCInventoryBase CTCShop CThingCreatureBase CThingPlayerCreature | none |
| 0x005BFF07 | C2DBoxF CCharString CDefPointerBase CDisplayManager CGraphicBankManager CPresentationIntervalDesc CRetailVector CRightHandedSet CSystemManager CTCBase CTCInventoryBase | none |
| 0x005C2D16 | CTCInventoryBase | none |
| 0x005C39F0 | CBase CBaseIntelligentPointer CClothingItemMap CIntelligentPointer CRetailHandleVector CTCInventoryBase CTCInventoryWeapons | none |
| 0x005CC512 | CTCInventoryWeapons | none |
| 0x005D9C60 | CDefPointer CTCInventoryItem | none |
| 0x0121AE20 | CStatic_01229030 | none |
| 0x0121AE30 | CStatic_01229060 | none |
| 0x01229030 | CBaseClassNonCopyable CDefPointeeBase CDefPointer CIVCountedPointeeBase CResource CTCBase CTCInventoryItem | none |
| 0x01229060 | CBaseClassNonCopyable CDefPointeeBase CDefPointer CIVCountedPointeeBase CResource CTCBase CTCInventoryItem | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCategory.h | FABLE_RETAIL_CCATEGORY_ONINVENTORYCLOSE | `CCategory::OnInventoryClose`, inline and empty; no code in Fable.exe | 0x005BD597 |
| engine/CCategory.h | FABLE_RETAIL_CCATEGORY_ONKILL | `CCategory::OnKill`; declaration only | 0x005BC9C8 |
| engine/CGraphicBankManager.h | FABLE_RETAIL_CGRAPHICBANKMANAGER_OPENGRAPHICBANK | `OpenGraphicBank` | 0x005BFF07 |
| engine/CIVCountedPointeeBase.h | FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_IN_STATIC | `Release` as the exit destructor of a static CDefPointer expands it | 0x01229030 0x01229060 |
| engine/CTCInventoryTrade.h | FABLE_RETAIL_CTCINVENTORYTRADE_CTOR | the constructor and `Alloc` | 0x004D3075 0x0059EB0C |
| engine/NInventory_CTCInventoryBase.h | FABLE_RETAIL_NINVENTORY_CITEM_ONKILL | `CItem::OnKill`, inline and empty; no code in Fable.exe | 0x005BC9C8 |

**Two statics.** 0x013B8C14 is `CTCInventoryItem::MostRecentThingDef` and 0x013B8C18 is `CTCInventoryItem::MostRecentInventoryItemDef`, both private. Ego_r.pdb and FableWin.pdb have an initializer and an exit destructor for each in tc_inventory_item.obj, and `CacheDef` (0x005D94B0) stores the thing definition in the first and the item definition in the second. The member `s_CachedItemDef` and the comment about it are gone from `engine/CTCInventoryItem.h`; no code in src, include or tests uses `s_CachedItemDef` or `s_CachedThingDef` any more. Six rows (0x005D9830 0x005D9870 0x005D98B0 0x005D98F0 0x005D9930 0x005D9970) still tell in a comment that the name was once a stand-in.

**Exit destructors.** 0x01229030 and 0x01229060 had private copies of CDefPointer and of its base classes; they stand on `engine/CDefPointer.h` and `engine/CTCInventoryItem.h` now. Their release loads the count, copies the pointer, forms the address of the count and stores the decremented value after the test. No form of `Release` in the shared header gives that together with the compiler's own copy of `~CDefPointer`, so `engine/CIVCountedPointeeBase.h` has one more form behind a switch that is off by default. The files end with the size option: it changes only the copy of `~CDefPointer` that nothing refers to, which equals its home 0x004D998F that way. The two initializers 0x0121AE20 and 0x0121AE30 defined an empty class made for one address each; they are thin rows of the exit destructors now.

**Trade.** The constructor takes a `CThing&` in both PDBs (it had `CThing*`). Its only caller is 0x004D3075, which is `CTCInventoryTrade::Alloc` in both PDBs and in this kit. Its map members come from the shared STLport header, so five calls lose stand-in names such as `CComponentPairMap`. One of the five, 0x004DF86C, has its real name at HEAD; the other four homes are in this kit.

**Twelve homes under the map members.** The default constructors of the four map types had placeholder names (`map@map_T_005b2706` and the like), and so did the tree constructor under each and the tree's base constructor under that. All twelve are instantiated from the shared `stlport/fable_map.h` now, one file for each map type; the tree and base rows are thin rows of the map's file.

| map type | members of CTCInventoryTrade | map | tree | tree base | header node |
| --- | --- | --- | --- | --- | --- |
| `map<CComponent*, pair<long,long>>` | ItemsToBuy, ItemsToSell | 0x005B2706 | 0x005B20F5 | 0x005B1C79 | 28 bytes |
| `map<CComponent*, CList*>` | SellListsByCategory, BuyListsByCategory, WantedListsByCategory | 0x005B2724 | 0x005B2136 | 0x005B1C9D | 24 bytes |
| `map<CComponent*, pair<CWideString,long>>` | NumBuyableThings, NumSellableThings, NumWantedThings | 0x005B2E6C | 0x005B2177 | 0x005B1CC1 | 28 bytes |
| `map<CComponent*, CComponent*>` | ItemBuyLists, ItemSellLists | 0x005B2747 | 0x005B21CA | 0x005B1CE5 | 24 bytes |

The member types are those of the class record in Ego_r.pdb. The decorated names of the four map constructors stand in FableWin.pdb (tc_inventory_trade.obj). The tree and tree base names stand in no PDB, because those builds use another standard library (`_Tree`, not `_Rb_tree`); they are the names the compiler makes from the member types. Other instances may have the same bytes; each home is the address that 0x0059EB0C calls, and Fable.exe has no other direct call of the twelve. As members of class templates they are pick-any.

**Nine rows without an edit.** 0x005BEC92 0x005D97F0 0x005D9830 0x005D9870 0x005D98B0 0x005D98F0 0x005D9930 0x005D9970 0x005D9B90 include engine/CTCInventoryItem.h, and their preprocessed text changes by the one declaration of the item definition's static. They are rows for that reason only. Their whole objects before and after are compared in `logs/whole_objects.txt` (bytes, relocations and symbol names of every section).

**Copies.** The option at the end of 0x005BE119 and 0x005D97D0 makes three older differing copies equal to their homes: CVectorMap::LowerBound (0x0040F020), which 0x005BE119 calls, and `~CDefPointer` and `Release` (0x004D998F, 0x004D69BC) in 0x005D97D0. One copy differs as at HEAD: `CThing::HasTC(ETCInterfaceType)` in 0x005BE119 (home 0x004118C0), which nothing refers to. Nineteen more unused ones stand in eight of the nine rows without an edit, whose objects the kit leaves as they are: `Release` and the destructor of CDefPointer<CDefClassBase> (0x00485033, 0x0048550C) in each of the eight, the same two of CDefPointer<CCarriedReadableDef const> (0x004D6B38, 0x004D9ADF) in 0x005D9970, and `SetDynamicCast` (0x00592F12) in 0x005D9B90.

**Data addresses.** `rebuild/oracles/data_vas.tsv` has the two old names at 0x013B8C14 and 0x013B8C18. It is no kit file; the landing makes it again.

**GetInventoryType and IsClothing share a file.** At HEAD the row of `CTCInventoryItem::IsClothing` (0x005D9C60) had a class of its own with `GetInventoryType` written inside it, so its object held a second, pick-any definition of 0x005D99D0, which is strong. Both functions now stand in the file of 0x005D9C60 on the shared headers, and the row 0x005D99D0 includes it. The compiler expands `GetInventoryType` as in Fable.exe and writes it once, strong as before. Ego_r.pdb and FableWin.pdb both have the two functions in one object file, tc_inventory_item.obj (Ego_r 0x0055A9A0 and 0x0055AC30, FableWin 0x01E03620 and 0x01E02B30). The number 0x12 is now `TCI_INVENTORY_CLOTHING` from engine/ETCInterfaceType.h.

**The name `_$E2`.** Both exit destructors have this name in their objects. The compiler makes it: the number counts the functions of one source file, so many addresses share it and nothing outside the file sees it. SELF_MULTI_OK.tsv lists the two addresses with this reason, as earlier kits did for the other `_$E2` rows.

**OnKill of the base and of its categories.** Slot 14 of the base's class table (0x01253DBC) is `NInventory::CTCInventoryBase::OnKill` (0x005BC9C8), but its row had a class of its own, `CTCInventoryBase_Retail`, so the function in the slot had no home under its name. The row stands on `engine/NInventory_CTCInventoryBase.h` and `engine/CCategory.h` now. It calls `NInventory::CCategory::OnKill` (0x005BC754), whose namespace was missing. The compiler computes the number of categories only once, which it does only when it has seen that the called function writes nothing. So both functions stood in one source file, and the row of 0x005BC754 includes the file of 0x005BC9C8. At HEAD that file defined `CCategory::OnKill` a second time as a strong function. `CCategory::OnKill` calls `CItem::OnKill` for every item. That function is empty and expanded, so nothing of it stands in Fable.exe at 0x005BC754; all three PDBs have its name. Both PDBs have `CTCInventoryBase::OnKill` as public and virtual, so the access letters of 0x005BC9C8 change from `QAE` to `UAE`.

**CloseInventory of the base.** Slot 31 of the same table is `NInventory::CTCInventoryBase::CloseInventory` (0x005BD597). Its row had the class `CTCInventoryBase_Retail` too, and local copies of `CPlayerGui`, its singleton base and the category. It stands on the shared headers now; the access letters change from `QAE` to `UAE`, because the function is public and virtual in both PDBs. For each category it calls `CCategory::OnInventoryClose`, which is empty and expanded: the loop in Fable.exe has no code for it. All three PDBs have this name; HEAD called the hook `CloseInventory`, which no PDB has for this class.

**"3 groups to look at" (`callkit.py`).** 0x0041E6D3 calls `GetDescription` (0x005D95C0) and 0x005AD571 calls `GetInventoryType` (0x005D99D0); both rows landed after the census was made, and both use the name of the home. 0x00584157 calls 0x005D9710 under the stand-in name `LookUpInventoryItemDef`, as at HEAD; the name stays bound to the address, so the row links as before.

**Tests.** Nine tests have small models of their own that used the made-up names of the two statics; they have the right names now and test the same as before. Every row's test was run with the new text and passes.

**Comments.** The head comments of the rows that moved to the shared headers are written anew; what they said about local models went with the models.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0059EB0C, 0x005BFF07, 0x005C39F0.
- Slot names against the homes: all 548 slots of the 6 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` (home 0x004118C0) in 0x005BE119
  - `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` (home 0x00485033) in 0x005D97F0, 0x005D9830, 0x005D9870, 0x005D98B0, 0x005D98F0, 0x005D9930, 0x005D9970, 0x005D9B90
  - `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` (home 0x0048550C) in 0x005D97F0, 0x005D9830, 0x005D9870, 0x005D98B0, 0x005D98F0, 0x005D9930, 0x005D9970, 0x005D9B90
  - `?Release@?$CDefPointer@$$CBVCCarriedReadableDef@@@@QAEXXZ` (home 0x004D6B38) in 0x005D9970
  - `??1?$CDefPointer@$$CBVCCarriedReadableDef@@@@QAE@XZ` (home 0x004D9ADF) in 0x005D9970
  - `??$SetDynamicCast@$$CBVCDefClassBase@@@?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@QAEXABV?$CDefPointer@$$CBVCDefClassBase@@@@@Z` (home 0x00592F12) in 0x005D9B90

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00440C40: 0x0047E07F.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 54.
- Behaviour tests (`logs/kit_tests.log`): 54 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 54 rows pass, 0 stop.
- Call targets (step 4c): C_INVSCREEN_1: 192 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 4 funclet rows left out
- Row data (step 4d): C_INVSCREEN_1: 54 rows read, 9 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 54 row objects, 0 clashes; 38 new self names, 27 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_INVSCREEN_1 renamed homes 38 call sites 166 groups to look at 3
- Local classes (`local_models.py`): 45 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 489 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 15 homes, 0x005B1C79, 0x005B1C9D, 0x005B1CC1, 0x005B1CE5, 0x005B20F5, 0x005B2136, 0x005B2177, 0x005B21CA, 0x005B2706, 0x005B2724, 0x005B2747, 0x005B2E6C, 0x005B320F, 0x005C2D16, 0x005CC512, go from strong to pick-any: 3 deleting destructors, 12 members of class templates (0x005B1C79, 0x005B1C9D, 0x005B1CC1, 0x005B1CE5, 0x005B20F5, 0x005B2136, 0x005B2177, 0x005B21CA, 0x005B2706, 0x005B2724, 0x005B2747, 0x005B2E6C).
- Full gate, all steps, on this stage: GATES_PASS on 357638007b (`logs/land_check.log`).

## Landing

- Queue subject: land: class tables of the inventory base, trade and weapons screens, and the cached item definitions by their own names (54 rows)
- Body: Six class tables come out of the shared headers now and equal Fable.exe slot by slot: CTCInventoryBase, CTCInventoryTrade (two), CTCInventoryWeapons (two) and the base NHeroInformationScreens::CBase. The two static definitions that CTCInventoryItem keeps have the names and the access of the PDBs, and GetInventoryShoppingValidity stands in its real class. No function byte changes.
- `rebuild/oracles/descriptive_names.tsv`: the line of 0x013B8C18 (`?s_CachedItemDef@CTCInventoryItem@@2V?$CDefPointer@$$CBVCInventoryItemDef@@@@A`) goes with this kit; the name was made up and the PDBs have the real one.
- `rebuild/oracles/data_vas.tsv` is not in the kit. After the landing has made it again, 0x013B8C14 should have `MostRecentThingDef` and 0x013B8C18 `MostRecentInventoryItemDef`, both of `CTCInventoryItem`, in place of the two old names.
