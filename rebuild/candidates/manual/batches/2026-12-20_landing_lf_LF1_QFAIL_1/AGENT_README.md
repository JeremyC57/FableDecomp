# LF1_QFAIL_1: CQuestManager::IsQuestFailed and CThingFilter_IsUnconscious::operator() define their PDB names instead of the shared fn_operator stand-in

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_QFAIL_1.tsv`, `logs/edits.patch`). Built at 9afac5a859. Gated at 9afac5a859: `KIT_LF1_QFAIL_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x004AF280 `?IsQuestFailed@CQuestManager@@QBE_NABVCCharString@@@Z` (was `?fn_operator@@YI_NPAXHH@Z`), 0x006A73E0 `??RCThingFilter_IsUnconscious@@QBE_NABVCThing@@@Z` (was `?fn_operator@@YI_NPAXHH@Z`).

**Headers.** engine/CQuestManager.h: guarded opt-in FABLE_RETAIL_CQUESTMANAGER_ISQUESTFAILED (declaration only, last in the class).

**Bodies.** Both MATCH and both always-false in retail (`xor al,al ; ret 4`), a design choice, not a retail bug. Tests use *Model names.
Ownership (main ruling 1): link_first ownership; only codex and in-flight addresses are refused. Resumed by LF5 after the 2026-12-19 stop (kit sources from rebuild/candidates/manual/wip/2026-12-19).

**Oracle names (2).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x004AF280 (`_global::ReturnFalse_ret4_004af280` -> `CQuestManager::IsQuestFailed`), 0x006A73E0 (`_global::ReturnFalse_ret4_006a73e0` -> `CThingFilter_IsUnconscious::operator`).

**Link items cleared (2).** 0x004AF280 and 0x006A73E0 (both C_strong): the two byte-identical bodies stop sharing the stand-in `fn_operator` spelling and each defines its own PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 004af280 split_fixable -> agree_pdb; 006a73e0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CQuestManager::IsQuestFailed and CThingFilter_IsUnconscious::operator() define their PDB names instead of the shared fn_operator stand-in, 2 rows, 2 tracker moves (LF1 kit LF1_QFAIL_1)`
- Body: `CQuestManager::IsQuestFailed 0x004AF280 and CThingFilter_IsUnconscious::operator() 0x006A73E0 take their PDB names. Built at 9afac5a859: 2 moves expected (split_fixable -> agree_pdb).`
