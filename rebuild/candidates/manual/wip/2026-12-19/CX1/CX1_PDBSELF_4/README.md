# CX1_PDBSELF_4: NInventory::CTCInventoryBase::Draw and CUserProfileManager::Release define their PDB names instead of stand-ins other rows also define

CX1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_PDBSELF_4.tsv`, `logs/edits.patch`). Built at 9ae962fe7f. Gated at 9ae962fe7f: `KIT_CX1_PDBSELF_4_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x005BC4D8 `?Draw@CTCInventoryBase@NInventory@@QAEXABVCEnginePrimitivePrepareInfo@@_N@Z` (was `?Hook@T@@QAEXHH@Z`), 0x00406DF0 `?Release@CUserProfileManager@@SIXXZ` (was `?Release_013b7d4c@@YAXXZ`).

**Headers.** Two guarded add-only opt-ins, off by default: FABLE_RETAIL_CTCINVENTORYBASE_DRAW (engine/NInventory_CTCInventoryBase.h) and FABLE_RETAIL_CUSERPROFILEMANAGER_RELEASE (engine/CUserProfileManager.h). Declarations only, no layout change, no flat-form edit.

**Rows.** 0x005BC4D8 was the shared two-int pad `Hook` stand-in; it is now the empty member on the shared class header (MATCH, 3 bytes). Its caller 0x0061B3C0 (CTCInventoryQuests::DrawPreparePrimitivesForRendering) binds the PDB spelling through a bodiless local declaration of the NInventory class (RELOCATION_MATCH; only the callee symbol changes). 0x00406DF0 was a free stand-in named after its global; it is now the static member (RELOCATION_MATCH, only the self symbol changes). Its caller 0x00401B80 includes the shared header instead of a free declaration (RELOCATION_MATCH).
**Ownership.** Both targets are Codex-released link-first items (CX1 list); the callers are binder rows (reserved.py with FABLE_LANE=P1 FABLE_LANE_ALSO="P2 P3 CODEX", link_first ownership).

**Oracle names (2).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x005BC4D8 (`_global::Nop_ret8_005bc4d8` -> `NInventory::CTCInventoryBase::Draw`), 0x00406DF0 (`_global::Release_013b7d4c` -> `CUserProfileManager::Release`).

**Link items cleared (2).** two group-1 collisions: each row stops defining a stand-in another row also defines, and its caller binds the PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00406df0 split_unknown -> agree_pdb; 005bc4d8 split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NInventory::CTCInventoryBase::Draw and CUserProfileManager::Release define their PDB names instead of stand-ins other rows also define, 5 rows, 2 tracker moves (CX1 kit CX1_PDBSELF_4)`
- Body: `Link-first group 1 (Codex-released): two rows that defined stand-in spellings shared with other rows now define NInventory::CTCInventoryBase::Draw and CUserProfileManager::Release (Ego_r + FableWin, address order checked) behind guarded add-only header opt-ins, and their callers bind those spellings. Built at 9ae962fe7f: 2 moves expected (split_unknown -> agree_pdb).`
