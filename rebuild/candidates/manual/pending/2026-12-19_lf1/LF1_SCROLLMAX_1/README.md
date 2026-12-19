# LF1_SCROLLMAX_1: NUISystem::CManager::GetDescriptionScrollingToMax defines its PDB name, and CScrollingViewport::ScrollChildren moves onto the shared NUISystem headers

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_SCROLLMAX_1.tsv`, `logs/edits.patch`). Built at 9afac5a859. Gated at 9afac5a859: `KIT_LF1_SCROLLMAX_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x0041CF2C `?GetDescriptionScrollingToMax@CManager@NUISystem@@QAE_NXZ` (was `?CTCInventoryBase_GetCanItemBeQuickAssigned@@YI_NPAUCTCInventoryBase@@@Z`).

**Headers.** None changed (the CManager DESCRIPTIONSCROLLING opt-in landed with CMANAGER_1).

**Folded binder.** 0x0053EDA0 CScrollingViewport::ScrollChildren is ported onto the shared NUISystem headers (RELOCATION_MATCH). The port shows that retail slot 33 (+0x84) is CComponent::ChangeTargetPositionDelta, not ChangePositionDelta as the old local view named it. Test: CManagerModel.
Ownership (main ruling 1): link_first ownership; only codex and in-flight addresses are refused. Resumed by LF5 after the 2026-12-19 stop (kit sources from rebuild/candidates/manual/wip/2026-12-19).

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x0041CF2C (`_global::GetMember_byte0xc8_0041cf2c` -> `NUISystem::CManager::GetDescriptionScrollingToMax`).

**Link items cleared (1).** 0x0041CF2C (U_split_alias_fixes): the row defines its PDB spelling and the binder 0x0053EDA0 now calls that spelling through the shared header.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 0041cf2c split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NUISystem::CManager::GetDescriptionScrollingToMax defines its PDB name, and CScrollingViewport::ScrollChildren moves onto the shared NUISystem headers, 1 rows, 1 tracker moves (LF1 kit LF1_SCROLLMAX_1)`
- Body: `NUISystem::CManager::GetDescriptionScrollingToMax 0x0041CF2C takes its PDB name and CScrollingViewport::ScrollChildren 0x0053EDA0 binds it on the shared NUISystem headers. Built at 9afac5a859: 1 moves expected (split_unknown -> agree_pdb).`
