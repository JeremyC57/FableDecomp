# LF1_CMANAGER_1: NUISystem::CManager's definition-manager setter and three description-scrolling accessors get their PDB names

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_CMANAGER_1.tsv`, `logs/edits.patch`). Built at b229ff5783. Gated at b229ff5783: `KIT_LF1_CMANAGER_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x0041CD89 `?SetDefinitionManager@CManager@NUISystem@@QAEXPAVCDefinitionManager@@@Z` (was `?Set@T@@QAEXH@Z`), 0x0041CF1F `?SetDescriptionScrollingToMax@CManager@NUISystem@@QAEX_N@Z` (was `?Set@T@@QAEXD@Z`), 0x0041CF33 `?SetDescriptionScrollingOffset@CManager@NUISystem@@QAEXM@Z` (was `?Set@T@@QAEXH@Z`), 0x0041CF40 `?GetDescriptionScrollingOffset@CManager@NUISystem@@QAEMXZ` (was `?Get@T@@QAEMXZ`).

**Headers.** Guarded add-only opt-in `FABLE_RETAIL_CMANAGER_DESCRIPTIONSCROLLING` in rebuild/include/engine/NUISystem_CManager.h: SetDefinitionManager, GetDescriptionScrollingToMax, GetDescriptionScrollingOffset, plus the two setters only where the existing FABLE_RETAIL_CMANAGER + FABLE_RETAIL_CMANAGER_ACTION block does not already declare them (non-virtual: no vftable or layout change).


**Oracle names (4).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x0041CD89 (`_global::SetMember_dword0x64_0041cd89` -> `NUISystem::CManager::SetDefinitionManager`), 0x0041CF1F (`_global::SetMember_byte0xc8_0041cf1f` -> `NUISystem::CManager::SetDescriptionScrollingToMax`), 0x0041CF33 (`_global::SetMember_dword0xc4_0041cf33` -> `NUISystem::CManager::SetDescriptionScrollingOffset`), 0x0041CF40 (`_global::GetMember_float0xc4_0041cf40` -> `NUISystem::CManager::GetDescriptionScrollingOffset`).

**Link items cleared (4).** each row stops defining the shared stand-in spelling (a group-1 collision) and defines its own PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 0041cd89 split_fixable -> agree_pdb; 0041cf1f split_fixable -> agree_pdb; 0041cf33 split_fixable -> agree_pdb; 0041cf40 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NUISystem::CManager's definition-manager setter and three description-scrolling accessors get their PDB names, 4 rows, 4 tracker moves (LF1 kit LF1_CMANAGER_1)`
- Body: `Link-first group 1: 0x0041CD89, 0x0041CF1F, 0x0041CF33, 0x0041CF40 defined shared stand-ins (T::Set / T::Get); they now define the Ego_r/FableWin accessors NUISystem::CManager::SetDefinitionManager / SetDescriptionScrollingToMax / SetDescriptionScrollingOffset / GetDescriptionScrollingOffset on the shared class header (guarded add-only opt-in FABLE_RETAIL_CMANAGER_DESCRIPTIONSCROLLING, which also declares GetDescriptionScrollingToMax for 0x0041CF2C, a Codex-reserved row left out). Built at b229ff5783: 4 moves expected (split_fixable -> agree_pdb).`
