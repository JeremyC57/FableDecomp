# runs/uMN (agent BEH34, 2026-12-07): 0x005D9050 stand-in self -> ?GetMaxNumberOfItems@CTCInventoryItem@@QBEJXZ -- READY (stands on HEAD alone)

| address | change | grade |
|---|---|---|
| 0x005D9050 | self `?CCategory_GetCategoryIdentifier@@YIHPAUCCategory@@@Z` (a `__fastcall` free function over padded local structs) -> `?GetMaxNumberOfItems@CTCInventoryItem@@QBEJXZ` (Ego_r 0x00559FA0 + FableWin 0x01E00D80, the const member overload): the landed twin GetInventoryType 0x005D9030's form (by-value `CDefPointer<const CInventoryItemDef>` copy, MaxNumberItems +0x40) on CTCInventoryItem.h (`_PDEF`, the landed `_GETMAXNUMBEROFITEMS_MEMBER`) + CInventoryItemDef.h | MATCH PASS strict headers + strict leaf (new test printing the registered PassPattern `PARITY_OK`; HEAD flags `/Oa` kept) |

Identity: Ego_r order GetInventoryType 0x00559F80 / GetMaxNumberOfItems 0x00559FA0 = retail 0x005D9030 / 0x005D9050; binders 0x00849700 / 0x00849380
(retail calls 0x0084980A / 0x00849513, the only two rel32 sites; no absolute reference) already emit the PDB spelling (reloc_bindings w 0x00849700).
Catalog label NInventory::CCategory::GetCategoryIdentifier is propagated (label_trust: 0 trusted rows); relabel.tsv -> CTCInventoryItem GetMaxNumberOfItems.
Headers: none changed. Checks: pk EQ=0 NEQ=0 NOADDR=7; GATE2 OK; relocation symbols XCHECK OK; land_check pre (no-claim) PASS.
Tables: none (the existing reloc_bindings line stays and now agrees with the self). EXPECTED_MOVES (trksim2 with relabel): 0x005D9050 split_fixable -> agree_pdb.
