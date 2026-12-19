# CX1_PDBSELF_1: three one-line members (CTCInventoryBase::SetBuildingThing, CTCBuyableHouse::GetIsInitiallyEmpty, CTCActionUseBase::SnapsToActionPoint) define their PDB names instead of stand-ins other rows also define

CX1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_PDBSELF_1.tsv`, `logs/edits.patch`). Built at c67fed64ab. Gated at c67fed64ab: `KIT_CX1_PDBSELF_1_GATES_PASS` (`logs/land_check.log`).

**Rows (3).** 0x005BC4CB `?SetBuildingThing@CTCInventoryBase@NInventory@@QAEXPAVCThing@@@Z` (was `?AddExclusiveObserver@@YIXPAUS@@PAX1@Z`), 0x006BF890 `?GetIsInitiallyEmpty@CTCBuyableHouse@@QBE_NXZ` (was `?CanBeHitByMeleeStrike@CTCShotDefinitionBase@@UAEEXZ`), 0x007EABE0 `?SnapsToActionPoint@CTCActionUseBase@@QBE_NXZ` (was `?CanBeHitByMeleeStrike@@YI_NPAUCTCShotDefinitionBase@@@Z`).

**Headers.** Three guarded add-only opt-ins, one declaration each, off by default: FABLE_RETAIL_CTCINVENTORYBASE_SETBUILDINGTHING (engine/NInventory_CTCInventoryBase.h), FABLE_RETAIL_CTCBUYABLEHOUSE_GETISINITIALLYEMPTY (engine/CTCBuyableHouse.h), FABLE_RETAIL_CTCACTIONUSEBASE_SNAPSTOACTIONPOINT (engine/CTCActionUseBase.h). Only the kit's own self rows define them; no layout change.

**Rows.** Each self row was a stand-in over a row-local view (`AddExclusiveObserver(S*, void*, void*)`, a `CanBeHitByMeleeStrike` virtual and a free `CanBeHitByMeleeStrike` over made-up shot-definition views: propagated labels) and is now the member body on the class's shared header (MATCH, 13 / 7 / 7 bytes). The three callers (0x00773B20, 0x0072F9E0, 0x0069FCE0) rename the callee (0x0069FCE0 through the shared engine/CTCActionUseBase.h, the other two in the row-local models they had at HEAD). Tests are standalone copies and are unchanged.
**Ownership.** The three targets are Codex-released link-first items (CX1 list); the callers are binder rows of the Claude lanes (reserved.py with FABLE_LANE=P1 FABLE_LANE_ALSO="P2 P3 CODEX", link_first ownership).

**Oracle names (3).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x005BC4CB (`_global::SetMember_dword0xb8_005bc4cb` -> `NInventory::CTCInventoryBase::SetBuildingThing`), 0x006BF890 (`CTCShotDefinitionBase::CanBeHitByMeleeStrike` -> `CTCBuyableHouse::GetIsInitiallyEmpty`), 0x007EABE0 (`_global::GetMember_dword0xc_derefbyte0x2c_007eabe0` -> `CTCActionUseBase::SnapsToActionPoint`).

**Link items cleared (3).** 0x005BC4CB stops defining `?AddExclusiveObserver@@YIXPAUS@@PAX1@Z` (2 rows), 0x006BF890 `?CanBeHitByMeleeStrike@CTCShotDefinitionBase@@UAEEXZ` (3 rows), 0x007EABE0 `?CanBeHitByMeleeStrike@@YI_NPAUCTCShotDefinitionBase@@@Z` (2 rows): three group-1 collisions cleared; each row and its caller now agree on the PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 005bc4cb split_unknown -> agree_pdb; 006bf890 split_unknown -> agree_pdb; 007eabe0 split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: three one-line members (CTCInventoryBase::SetBuildingThing, CTCBuyableHouse::GetIsInitiallyEmpty, CTCActionUseBase::SnapsToActionPoint) define their PDB names instead of stand-ins other rows also define, 3 rows, 3 tracker moves (CX1 kit CX1_PDBSELF_1)`
- Body: `Link-first group 1 (Codex-released): 0x005BC4CB, 0x006BF890 and 0x007EABE0 defined stand-in spellings that other rows also define; they now define NInventory::CTCInventoryBase::SetBuildingThing, CTCBuyableHouse::GetIsInitiallyEmpty and CTCActionUseBase::SnapsToActionPoint (Ego_r + FableWin) on their shared headers behind guarded add-only opt-ins, and their three callers bind those spellings. Built at c67fed64ab: 3 moves expected (split_unknown -> agree_pdb).`
