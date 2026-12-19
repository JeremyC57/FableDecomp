# CX1_PDBSELF_4: CUserProfileManager::Release defines its PDB name instead of a stand-in another row also defines

CX1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_PDBSELF_4.tsv`, `logs/edits.patch`). Built at 286118c08c. Gated at 286118c08c: `KIT_CX1_PDBSELF_4_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00406DF0 `?Release@CUserProfileManager@@SIXXZ` (was `?Release_013b7d4c@@YAXXZ`).

**Headers.** One guarded add-only opt-in, off by default: FABLE_RETAIL_CUSERPROFILEMANAGER_RELEASE (engine/CUserProfileManager.h). Declaration only, no layout change.

**Rows.** 0x00406DF0 was a free stand-in named after its global; it is now the static member (RELOCATION_MATCH, only the self symbol changes). Its caller 0x00401B80 includes the shared header instead of a free declaration (RELOCATION_MATCH).
**Split (coordinator, 2026-12-19).** The first build of this kit also carried NInventory::CTCInventoryBase::Draw 0x005BC4D8; its two callers reached the name through a row-local class declaration, which the shared-header rule does not allow. That half is out of this kit (CX1_INVDRAW_1: the callers are ported onto the shared header, or the row is held).
**Ownership.** The target is a Codex-released link-first item (CX1 list); the caller is a binder row (reserved.py with FABLE_LANE=P1 FABLE_LANE_ALSO="P2 P3 CODEX", link_first ownership).

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00406DF0 (`_global::Release_013b7d4c` -> `CUserProfileManager::Release`).

**Link items cleared (1).** one group-1 collision: the row stops defining a stand-in another row also defines, and its caller binds the PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00406df0 split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CUserProfileManager::Release defines its PDB name instead of a stand-in another row also defines, 2 rows, 1 tracker moves (CX1 kit CX1_PDBSELF_4)`
- Body: `Link-first group 1 (Codex-released): the row that defined a stand-in spelling shared with another row now defines CUserProfileManager::Release (Ego_r + FableWin, address order checked) behind a guarded add-only header opt-in, and its caller binds that spelling. Built at 286118c08c: 1 moves expected (split_unknown -> agree_pdb).`
